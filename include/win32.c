/* NOTE(josh): This file basically holds any function that directly calls a win32 API function. It's mostly expected to be utility functions like
 * file I/O and memory allocation. */


/* for windows functions we need */
#include <windows.h>


/* logging and assertions */

/* if condition is false, a negative length array will be declared, and compiler will throw an error. Name of the array will be in the error 
 * message, so the array name is the error message */
#define static_assert(condition, message) \
	typedef char static_assertion_##message[(condition)?1:-1]

/* assert, and log what the condition was that failed, as well as file, line no., and function name */
#define assert(condition) \
if(!(condition)) \
{ \
   log_console(LOG_RED | LOG_BOLD, "[ASSERT]: "); \
   log_console(LOG_RED, "Condition: %s\n          File: %s\n          Line: %d\n          Function: %s\n",  \
			   #condition, __FILE__, __LINE__, __FUNCTION__); \
	__builtin_trap(); \
}

#ifdef AOC_DEBUG_BUILD
#define debug_assert(condition)	assert(condition)
#else
#define debug_assert(condition)
#endif


/* Jeff Roberts/Sean Barrett implemented *printf functions for RAD game tools. I am using it here under the public domain license 
   https://github.com/nothings/stb_sprintf 
 
   Since I am not linking C runtime library/C standard library, I needed a vsnprintf implementation, and did not have time to write my own
   before advent of code started */
#define STB_SPRINTF_IMPLEMENTATION
#include <stb_sprintf.h>
#include <stdarg.h> /* variadic argument stuff */

enum { /* win32 console text attributes enum for ease of use */
    LOG_BLUE   = 1,
    LOG_GREEN  = 2,
    LOG_RED    = 4,
    LOG_WHITE  = 7,
    LOG_BOLD   = 8,
    LOG_BACK_BLUE  = 16,
    LOG_BACK_GREEN = 32,
    LOG_BACK_RED   = 64,
    LOG_BACK_WHITE = 112,
    LOG_BACK_BOLD  = 128
};


#define MAX_LOG_MESSAGE_SIZE 32768
static char g_log_buffer[MAX_LOG_MESSAGE_SIZE];
void log_console(i32 text_attribute, const char *message, ...)
{
	/* put the format string in buffer */
	va_list arg_ptr;
	va_start(arg_ptr, message);
	i32 bytes_written = stbsp_vsnprintf(g_log_buffer, MAX_LOG_MESSAGE_SIZE, message, arg_ptr);
	va_end(arg_ptr);

	/* get stdout */
	HANDLE stdout_handle = GetStdHandle(STD_OUTPUT_HANDLE);

	/* NOTE(josh): unfortunately, this will just fail silently, but it's never happend to me, so... */
	if(stdout_handle == INVALID_HANDLE_VALUE) { return; } 

	/* write to stdout */
	SetConsoleTextAttribute(stdout_handle, text_attribute); 
	WriteFile(stdout_handle, g_log_buffer, bytes_written, 0, 0);
	SetConsoleTextAttribute(stdout_handle, 7); /* restore console text attributes to default */
}

#ifdef AOC_DEBUG_BUILD /* check for debug build */
#define log_trace(message, ...) \
{ \
	log_console(LOG_WHITE, "[TRACE]: "); \
	log_console(LOG_WHITE, message, ##__VA_ARGS__); \
	log_console(0, "\n"); \
}
#define log_debug(message, ...) \
{ \
	log_console(LOG_BLUE, "[DEBUG]: "); \
	log_console(LOG_WHITE, message, ##__VA_ARGS__); \
	log_console(0, "\n"); \
}

#else /* regular build */
#define log_trace(message, ...)
#define log_debug(message, ...)

#endif /* end of debug build check */

#define log_info(message, ...) \
{ \
	log_console(LOG_GREEN, "[INFO]:  "); \
	log_console(LOG_WHITE, message, ##__VA_ARGS__); \
	log_console(0, "\n"); \
}

#define log_warn(message, ...) \
{ \
	log_console(LOG_GREEN | LOG_RED, "[WARN]:  "); \
	log_console(LOG_WHITE, message, ##__VA_ARGS__); \
	log_console(0, "\n"); \
}

#define log_error(message, ...) \
{ \
	log_console(LOG_RED, "[ERROR]: "); \
	log_console(LOG_WHITE, message, ##__VA_ARGS__); \
	log_console(0, "\n"); \
}


/* string utils */

/* basically ripped stbsp__strlen_limited from include/stb_sprintf.h, but go 8 bytes at a time instead. */
/* TODO(josh): hacker's delight, chapter 6, section 1, has alternative approach. Would be fun to do performance comparison */
/* TODO(josh): could also do SIMD, go 16 or even 32 bytes at a time */
u64 string_length(const char *string, u64 limit)
{
	const char *s = string;	

	/* get up to 8-byte alignment */
	for(;;) {
		if(((u64)s & 7ULL) == 0)
			break;

		if(!limit || s == 0)
			return((u64)(s - string));

		s++;
		limit--;
	}

	/* scan 8 bytes at a time */
	while(limit >= 8) {
		u64 v = *((u64 *)s);
		if((v - 0x0101010101010101ULL) & (~v) & 0x8080808080808080ULL)
			break;

		s += 8;
		limit -= 8;
	}

	/* handle last few chars */
	while(limit && *s) {
		s++;
		limit--;
	}

	return((u64)(s - string));
}


/* arenas/memory management */

typedef struct {
	u64 used_bytes;
	u64 committed_bytes;
	u64 reserved_bytes;
} arena;

/* 1 MB. Input file for AOC day 1 is like 10K, 1MB should be PLENTY. */
#define ARENA_DEFAULT_RESERVATION_SIZE (4096 * 1024)
/* NOTE(josh): pass 0, to get default reservation size, which is pretty big */
/* TODO(josh): be able to select a starting commit size */
arena *arena_create(u64 reservation_size)
{
	/* TODO(josh): technically should figure out the page size/allocation granularity on the machine,
	 * but I am 99% sure it's 4KB on the machine I'm developing on */
	arena *a;
	if(reservation_size == 0) { reservation_size = ARENA_DEFAULT_RESERVATION_SIZE; }
	void *reserve_address = VirtualAlloc(0, reservation_size, MEM_RESERVE, PAGE_READWRITE);
	/* start by committing 64K */
	a = VirtualAlloc(reserve_address, 64 * 1024, MEM_COMMIT, PAGE_READWRITE);
	assert(a);
	assert(reserve_address == (void *)a);
	a->used_bytes = sizeof(arena);
	a->committed_bytes = 64 * 1024;
	a->reserved_bytes = ARENA_DEFAULT_RESERVATION_SIZE;
	/* XXX: that work? */
	return(a);
}

/* XXX(josh): I have no idea if this arena works, we will see */
void arena_release(arena *a)
{
	u64 size = a->reserved_bytes;
	assert(VirtualFree(a, size, MEM_RELEASE));
}

void *arena_push(arena *a, u64 size, b32 zero_initialize)
{
	a->used_bytes += size;
	if(a->used_bytes >= a->committed_bytes) { /* commit more bytes */
		if(a->committed_bytes * 2 <= a->reserved_bytes) {
			log_debug("Resizing arena... (%llu used, %llu committed)", a->used_bytes, a->committed_bytes);
			void *commit_address = VirtualAlloc((void *)a + a->committed_bytes, a->committed_bytes, MEM_COMMIT, PAGE_READWRITE);
			assert(commit_address == ((void *)a + a->committed_bytes));
			a->committed_bytes = 2 * a->committed_bytes;
		}
		else
		{
			log_warn("%s - Cannot commit more memory. Returning 0\n\treserved: %llu bytes\n\tcommitted: %llu bytes\n\trequested for commit: %llu bytes", 
			          __FUNCTION__, a->reserved_bytes, a->committed_bytes, a->committed_bytes);
			return(0);
		}
	}
	if(zero_initialize)
		memset((void *)a + a->used_bytes - size, 0, size); /* TODO(josh): implement x86 SIMD memset */
	return((void *)a + a->used_bytes - size);
}

void arena_pop(arena *a, u64 size)
{
	if(a->used_bytes < size) {
		log_error("%s - Cannot pop %llu bytes. Only %llu bytes have been allocated. "
		         "Continuing to use memory allocated with this arena will lead to undefined behavior", 
		          size, a->used_bytes);
		return;
	}

	a->used_bytes -= size;
}

/* returns the address of the tip of the arena */
void *arena_get_end(arena *a)
{
	return((void *)a + a->used_bytes);
}

#define push_array(arena, type, count) (type *)arena_push((arena), sizeof(type) * (count), 0)
#define push_array_zero(arena, type, count) (type *)arena_push((arena), sizeof(type) * (count), 1)
#define pop_array(arena, type, count) arena_pop((arena), sizeof(type) * (count))
#define push_struct(arena, type) push_array((arena), type, 1)
#define push_struct_zero(arena, type) push_array_zero((arena), type, 1)
#define pop_struct(arena, type) pop_array((arena), type, 1)


/* parse command line args for when mainCRTStartup() is the entry point */
#ifdef AOC_DEBUG_BUILD
#else
/* NOTE(josh): this does edit the data at the GetCommandLineA() address in place. XXX: that may cause problems? */
/* returns argv. stores argc to the address passed as "argc" parameter. */
char **win32_parse_command_line_args(i32 *argc, arena *memory)
{
	char *arg_string = GetCommandLineA();

	*argc = 0;
	char *arg_start = arg_string;
	char **argv = arena_push(memory, sizeof(char *), 0);
	for(;;)
	{
		if(*arg_string == ' ' || *arg_string == 0) {

			/* store this arg */
			arena_push(memory, sizeof(char *), 0); 
			argv[*argc] = arg_start;
			char *arg_end = arg_string;
			(*argc)++;

			/* get to next arg */
			while(*arg_string == ' ') { arg_string++; }
			arg_start = arg_string;

			/* null terminate this arg */
			*arg_end = 0;

			/* end of command line string */
			if(*arg_string == 0)
				break;
		}
		else
		{
			arg_string++;
		}
	}

	return(argv);
}
#endif


/* file I/O */

b32 read_file_into_buffer(const char *filename, void *buffer, u64 buffer_size)
{
	/* open a read only file and only open it if it exists */
	HANDLE file_handle = CreateFileA(
		filename, 
		GENERIC_READ, 
		0,
		0, 
		OPEN_EXISTING, 
		FILE_ATTRIBUTE_NORMAL, 
		0);
	
	if(file_handle == INVALID_HANDLE_VALUE)
	{
		log_error("read_file_into_buffer: CreateFileA failed on file: '%s' (error code: %d)", filename, GetLastError());
		return(false);
	}

	DWORD bytes_read;

	if(!ReadFile(file_handle, buffer, (DWORD)buffer_size, &bytes_read, 0))
	{
		log_error("read_file_into_buffer: ReadFile failed on file: '%s' (error code: %d)", filename, GetLastError());
		return(false);
	}

	assert((u64)bytes_read <= buffer_size);

	if(!CloseHandle(file_handle))
	{
		log_error("read_file_into_buffer: CloseHandle failed on file: '%s' (error code: %d)", filename, GetLastError());
		return(false);
	}

	return(true);
}

u64 get_file_size(const char *filename)
{
	/* open a file only if it exists */
	HANDLE file_handle = CreateFileA(
		filename, 
		0, 
		0,
		0,
		OPEN_EXISTING, 
		FILE_ATTRIBUTE_NORMAL, 
		0); 
	
	if(file_handle == INVALID_HANDLE_VALUE)
	{
		log_error("get_file_size: CreateFileA failed on file: '%s' (error code: %d)", filename, GetLastError());
		return(0);
	}

	/* get the file's size */
	ULARGE_INTEGER file_size_union;
	file_size_union.LowPart = (u64)GetFileSize(file_handle, &(file_size_union.HighPart));

	if(file_size_union.LowPart == INVALID_FILE_SIZE)
	{
		log_error("get_file_size: GetFileSize failed on file: '%s' (error code: %d)", filename, GetLastError());
		return(0);
	}

	if(!CloseHandle(file_handle))
	{
		log_error("get_file_size: CloseHandle failed on file: '%s' (error code: %d)", filename, GetLastError());
		return(0);
	}

	u64 file_size = (u64)file_size_union.QuadPart;
	return(file_size);
}

/* utility function that combines usual steps of getting a file's contents into a buffer 
 * 1) get the file's size
 * 2) create a buffer based on the file's size
 * 3) read the file contents into that buffer
 *
 * the resulting buffer is null terminated, so "size" is really the string length,
 * not exactly the buffer size
 */
char *get_file_contents(arena *memory, const char *filepath, u64 *size)
{
	*size = get_file_size(filepath);
	char *file_contents = push_array(memory, char, *size + 1);
	assert(read_file_into_buffer(filepath, file_contents, *size));
	file_contents[*size] = '\0'; 
	return(file_contents);
}

/* tokenizer */
typedef struct {
	u64 length;
	char *data;
} token;

token *tokenize(arena *memory, char *stream, u64 size, u64 *token_count)
{
	/* initially push a token count equal to the filesize, and
	 * we'll pop unused tokens slots off the arena before exiting */
	*token_count = 0;
	token *tokens = push_array(memory, token, size);

	b32 whitespace = false;
	u64 token_length = 0;
	while(*stream) {
		switch(*stream)
		{
			case '\n':
			case '\r':
			case ' ':
			case '\t':
			{
				if(whitespace) { /* do nothing */ } 
				else {
					whitespace = true;
					*stream = 0; /* null terminate current token */
					tokens[*token_count].length = token_length;
					tokens[*token_count].data   = stream - token_length;
					(*token_count)++;
					token_length = 0;
				}
			} break;
			default:
			{
				whitespace = false;
				token_length++;
			} break;
		}
		stream++;
	}

	pop_array(memory, token, size - *token_count);
	return(tokens);
}
