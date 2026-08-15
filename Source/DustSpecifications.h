#ifndef ARIZONA__DustSpecs
#define ARIZONA__DustSpecs

/* Include */
#include "Basic.h"
#include <time.h>

/* Specifications */
// instructions
typedef ARIZONA__address DUST__cell;
typedef ARIZONA__u8 DUST__instruction_ID;
typedef ARIZONA__u8 DUST__flag_ID;
typedef ARIZONA__u8 DUST__operation_ID;
typedef ARIZONA__u16 DUST__cell_ID;
typedef ARIZONA__u64 DUST__instruction_count;
#define DUST__define__run_forever (ARIZONA__u64)-1
#define DUST__define__input_string_max_length 256 // is part of fgets instruction and nothing else
#define DUST__define__max_allocation_size 0x100000000

// cell related types
typedef ARIZONA__u64 DUST__cell_count;
typedef DUST__cell_count DUST__cell_index;
typedef ARIZONA__u64 DUST__cell_integer_value;
#define DUST__unused_cell_ID 0

// invalids
#define DUST__define__null_offset_ID -1
#define DUST__define__null_call_ID -1
#define DUST__define__invalid_abstraction_call_ID -1

// scraplet types
typedef enum DUST__st {
    // scraplet types
    DUST__st__instruction_ID,
    DUST__st__flag_ID,
    DUST__st__operation_ID,
    DUST__st__cell_ID,
    DUST__st__cell,

    // count
    DUST__st__COUNT,
} DUST__st;

// context cell organization defines
// cell type
typedef enum DUST__rt {
    // start of defined values
    DUST__rt__START = 0,

    // basic cells
    DUST__rt__program_start_address = DUST__rt__START,
    DUST__rt__program_end_address,
    DUST__rt__program_current_address,
    DUST__rt__error_code,
    DUST__rt__flags_0,
    DUST__rt__flags_1,
    DUST__rt__flags_2,
    DUST__rt__flags_3,
    DUST__rt__address_catch_toggle,

    // end of defined cells
    DUST__rt__END,

    // count
    DUST__rt__RESERVED_COUNT = DUST__rt__END - DUST__rt__START,

    // statistics
    DUST__rt__FIRST_ID = DUST__rt__START,
    DUST__rt__LAST_ID = 65535, // NUMBER DOES NOT CHANGE!
    DUST__rt__TOTAL_COUNT = DUST__rt__LAST_ID + 1,
} DUST__rt;

// context
typedef struct DUST__context {
    DUST__cell cells[DUST__rt__TOTAL_COUNT];
} DUST__context;

// instruction type and instruction ID defines (type number is also ID)
typedef enum DUST__it {
    // start of defined instructions
    DUST__it__START = 0,

    // defined instructions
    DUST__it__stop = DUST__it__START, // returns context to caller
    DUST__it__write_cell, // overwrites entire cell with hard coded value
    DUST__it__operate, // inter-cell operations
    DUST__it__request_memory, // allocate request
    DUST__it__return_memory, // deallocate request
    DUST__it__address_to_cell, // read memory into cell
    DUST__it__cell_to_address, // write cell to memory
    DUST__it__file_to_buffer, // get file into buffer
    DUST__it__buffer_to_file, // write buffer to disk
    DUST__it__delete_file, // deletes a file
    DUST__it__buffer_to_buffer__low_to_high, // copy data from one buffer to another of the same size in the low to high direction
    DUST__it__buffer_to_buffer__high_to_low, // copy data from one buffer to another of the same size in the high to low direction
    DUST__it__compile, // compile one or more source files to an anvil program
    DUST__it__run, // run context (both until finished and run one instruction)
    DUST__it__get_time, // get time in seconds and nano seconds
    DUST__it__debug__putchar, // print one character to stdout
    DUST__it__debug__fgets, // read one line from stdin
    DUST__it__debug__mark_data_section, // mark a section of data (NOP)
    DUST__it__debug__mark_code_section, // mark a section of code (NOP)
    DUST__it__debug__get_current_context, // gets the current context as a buffer
    DUST__it__debug__search_for_allocation, // takes a buffer and searches for an allocation it fits inside of, if not found, null buffer

    // end of defined instruction types
    DUST__it__END,

    // count
    DUST__it__COUNT = DUST__it__END - DUST__it__START,
} DUST__it;

// instruction length types
typedef enum DUST__ilt {
    DUST__ilt__stop = sizeof(DUST__instruction_ID),
    DUST__ilt__write_cell = sizeof(DUST__instruction_ID) + sizeof(DUST__cell) + sizeof(DUST__cell_ID),
    DUST__ilt__operate = sizeof(DUST__instruction_ID) + sizeof(DUST__flag_ID) + sizeof(DUST__operation_ID) + (sizeof(DUST__cell_ID) * 4),
    DUST__ilt__request_memory = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 3),
    DUST__ilt__return_memory = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 2),
    DUST__ilt__address_to_cell = sizeof(DUST__instruction_ID) + sizeof(DUST__flag_ID) + (sizeof(DUST__cell_ID) * 3),
    DUST__ilt__cell_to_address = sizeof(DUST__instruction_ID) + sizeof(DUST__flag_ID) + (sizeof(DUST__cell_ID) * 3),
    DUST__ilt__file_to_buffer = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 4),
    DUST__ilt__buffer_to_file = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 4),
    DUST__ilt__delete_file = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 2),
    DUST__ilt__buffer_to_buffer__low_to_high = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 4),
    DUST__ilt__buffer_to_buffer__high_to_low = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 4),
    DUST__ilt__compile = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 15),
    DUST__ilt__run = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 3),
    DUST__ilt__get_time = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 2),
    DUST__ilt__debug__putchar = sizeof(DUST__instruction_ID) + sizeof(DUST__cell_ID),
    DUST__ilt__debug__fgets = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 2),
    DUST__ilt__debug__mark_data_section = sizeof(DUST__instruction_ID) + sizeof(DUST__cell),
    DUST__ilt__debug__mark_code_section = sizeof(DUST__instruction_ID) + sizeof(DUST__cell),
    DUST__ilt__debug__get_current_context = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 2),
    DUST__ilt__debug__search_for_allocation = sizeof(DUST__instruction_ID) + (sizeof(DUST__cell_ID) * 5),
} DUST__ilt;

// error codes
typedef enum DUST__et {
    // error codes
    DUST__et__no_error = 0,
    DUST__et__invalid_instruction_ID,
    DUST__et__divide_by_zero,
    DUST__et__modulous_by_zero,
    DUST__et__file_not_found,
    DUST__et__file_not_created,
    DUST__et__invalid_address__address_to_cell,
    DUST__et__invalid_address__cell_to_address,
    DUST__et__internal_allocation_tracking_error__could_not_record_buffer,
    DUST__et__invalid_allocation__allocation_does_not_exist,
    DUST__et__invalid_allocation__requested_memory_too_large,
    DUST__et__invalid_address_range,
    DUST__et__buffer_to_buffer__buffers_are_different_sizes,
    DUST__et__compile__compilation_error,
    DUST__et__compile__invalid_input_configuration,
    DUST__et__program_ran_out_of_instructions,
    DUST__et__program_ran_out_of_instruction_parameters,

    // count
    DUST__et__COUNT,
} DUST__et;

// operation types
typedef enum DUST__ot {
    // start
    DUST__ot__START = 0,

    // copy
    DUST__ot__cell_to_cell = DUST__ot__START, // copies one cell to another without transformation

    // binary operations
    DUST__ot__bits_or,
    DUST__ot__bits_invert,
    DUST__ot__bits_and,
    DUST__ot__bits_xor,
    DUST__ot__bits_shift_higher,
    DUST__ot__bits_shift_lower,
    DUST__ot__bits_overwrite,

    // arithmetic operations
    DUST__ot__integer_add,
    DUST__ot__integer_subtract,
    DUST__ot__integer_multiply,
    DUST__ot__integer_division,
    DUST__ot__integer_modulous,

    // comparison operations
    DUST__ot__integer_within_range, // equivalent to (range_start <= integer_n && integer_n <= range_end) -> boolean

    // flag operations
    DUST__ot__flag_or,
    DUST__ot__flag_invert,
    DUST__ot__flag_and,
    DUST__ot__flag_xor,
    DUST__ot__flag_get,
    DUST__ot__flag_set,

    // end
    DUST__ot__END = DUST__ot__flag_set,

    // count
    DUST__ot__COUNT = DUST__ot__END - DUST__ot__START + 1,
} DUST__ot;

// should the next instruction process
// next instruction type
typedef enum DUST__nit {
    // next instruction types
    DUST__nit__return_context,
    DUST__nit__next_instruction,

    // count
    DUST__nit__COUNT,
} DUST__nit;

#endif
