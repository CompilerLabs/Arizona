#ifndef ARIZONA__Basic
#define ARIZONA__Basic

/* Include */
// C
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

/* Define */
// types
typedef uint8_t ARIZONA__u8;
typedef uint16_t ARIZONA__u16;
typedef uint32_t ARIZONA__u32;
typedef uint64_t ARIZONA__u64;
typedef int8_t ARIZONA__s8;
typedef int16_t ARIZONA__s16;
typedef int32_t ARIZONA__s32;
typedef int64_t ARIZONA__s64;

// aliases
typedef ARIZONA__u8 u8;
typedef ARIZONA__u16 u16;
typedef ARIZONA__u32 u32;
typedef ARIZONA__u64 u64;
typedef ARIZONA__s8 s8;
typedef ARIZONA__s16 s16;
typedef ARIZONA__s32 s32;
typedef ARIZONA__s64 s64;

// pointers
typedef void* ARIZONA__address;
#define ARIZONA__define__null_address 0
#define ARIZONA__define__null_flag 0

// general
typedef ARIZONA__u8 ARIZONA__character;
typedef ARIZONA__u64 ARIZONA__file_index;
typedef ARIZONA__u64 ARIZONA__line_number;
typedef ARIZONA__u64 ARIZONA__character_index;
typedef ARIZONA__u64 ARIZONA__tab_count;
typedef ARIZONA__u64 ARIZONA__length;
typedef ARIZONA__u64 ARIZONA__bit_count;
typedef ARIZONA__u64 ARIZONA__byte_count;
typedef ARIZONA__u64 ARIZONA__digit_count;
#define ARIZONA__define__bits_in_byte 8
#define ARIZONA__define__zero_length 0

// boolean type
typedef enum ARIZONA__bt {
	ARIZONA__bt__false = 0,
	ARIZONA__bt__true = 1,
	ARIZONA__bt__COUNT = 2,
} ARIZONA__bt;

// file index
#define ARIZONA__define__null_file_index_ID -1

/* Allocation */
// return memory to OS
void ARIZONA__close__allocation(ARIZONA__address start, ARIZONA__address end) {
	// do useless operation to quiet compiler
	end = end;

	// return memory
	free(start);

	return;
}

// ask OS for memory
ARIZONA__address ARIZONA__open__allocation(ARIZONA__length length) {
	// return allocation
	return (ARIZONA__address)malloc(length);
}

/* Buffer */
// buffer
typedef struct ARIZONA__buffer {
	ARIZONA__address start;
	ARIZONA__address end;
} ARIZONA__buffer;

// close buffer
void ARIZONA__close__buffer(ARIZONA__buffer buffer) {
	// close allocation
	ARIZONA__close__allocation(buffer.start, buffer.end);

	return;
}

// create buffer to have specific exact contents
ARIZONA__buffer ARIZONA__create__buffer(ARIZONA__address start, ARIZONA__address end) {
	ARIZONA__buffer output;

	// setup output
	output.start = start;
	output.end = end;

	return output;
}

// create buffer in it's standard null setup
ARIZONA__buffer ARIZONA__create_null__buffer() {
	// return standard null buffer
	return ARIZONA__create__buffer(ARIZONA__define__null_address, ARIZONA__define__null_address);
}

// calculate buffer length
ARIZONA__length ARIZONA__calculate__buffer_length(ARIZONA__buffer buffer) {
    return (ARIZONA__length)((u8*)buffer.end - (u8*)buffer.start) + 1;
}

// check to see if the pointers in the buffers are equal
ARIZONA__bt ARIZONA__calculate__buffer_addresses_equal(ARIZONA__buffer a, ARIZONA__buffer b) {
    return (ARIZONA__bt)((a.start == b.start) && (a.end == b.end));
}

// check to see if the contents in the buffers are identical
ARIZONA__bt ARIZONA__calculate__buffer_contents_equal(ARIZONA__buffer a, ARIZONA__buffer b) {
    // check if names are same length
    if (ARIZONA__calculate__buffer_length(a) != ARIZONA__calculate__buffer_length(b)) {
        // not same length so not identical
        return ARIZONA__bt__false;
    }

    // get pointers
    ARIZONA__address a_current = a.start;
    ARIZONA__address b_current = b.start;

    // check each character
    while (a_current <= a.end) {
        // check character
        if (*(ARIZONA__character*)a_current != *(ARIZONA__character*)b_current) {
            // character not identical, string not identical
            return ARIZONA__bt__false;
        }

        // next characters
        a_current += sizeof(ARIZONA__character);
        b_current += sizeof(ARIZONA__character);
    }

    // no issues found, buffers are identical
    return ARIZONA__bt__true;
}

ARIZONA__bt ARIZONA__calculate__buffer_starts_with_buffer(ARIZONA__buffer searching_in, ARIZONA__buffer searching_for) {
    // ensure search is larger than the buffer
    if (ARIZONA__calculate__buffer_length(searching_in) < ARIZONA__calculate__buffer_length(searching_for)) {
        // not bigger or equal, thus impossible to contain
        return ARIZONA__bt__false;
    }

    return ARIZONA__calculate__buffer_contents_equal(searching_for, ARIZONA__create__buffer(searching_in.start, searching_in.start + ARIZONA__calculate__buffer_length(searching_for) - 1));
}

// calculate buffer contains range
ARIZONA__bt ARIZONA__calculate__buffer_range_in_buffer_range_inclusive(ARIZONA__buffer outside, ARIZONA__buffer inside) {
    // return calculation
    return (ARIZONA__bt)((outside.start <= inside.start) && (outside.end >= inside.end));
}

// check to see if it is an empty buffer
ARIZONA__bt ARIZONA__check__empty_buffer(ARIZONA__buffer buffer) {
    // return calculation
    return (ARIZONA__bt)(buffer.start == ARIZONA__define__null_address);
}

// open buffer
ARIZONA__buffer ARIZONA__open__buffer(ARIZONA__length length) {
	ARIZONA__buffer output;

	// attempt allocation
	output.start = ARIZONA__open__allocation(length);

	// set end of buffer according to allocation success
	if (output.start != ARIZONA__define__null_address) {
		output.end = (ARIZONA__address)((((ARIZONA__u64)output.start) + length) - 1);
	} else {
		output.end = ARIZONA__define__null_address;
	}

	return output;
}

// check if buffers are the same size
ARIZONA__bt ARIZONA__calculate__are_buffers_same_size(ARIZONA__buffer a, ARIZONA__buffer b) {
    // return calculation
    return (ARIZONA__bt)((a.end - a.start) == (b.end - b.start));
}

// copy buffer
void ARIZONA__copy__buffer(ARIZONA__buffer source, ARIZONA__buffer destination, ARIZONA__bt* error) {
    // check for invalid buffer
    if (ARIZONA__calculate__are_buffers_same_size(source, destination) == ARIZONA__bt__true && source.start <= source.end && destination.start <= destination.end) {
        // copy buffer
        for (ARIZONA__length byte_index = 0; byte_index < (ARIZONA__length)(destination.end - destination.start) + 1; byte_index++) {
            // copy byte
            ((ARIZONA__u8*)destination.start)[byte_index] = ((ARIZONA__u8*)source.start)[byte_index];
        }
    } else {
        // set error
        *error = ARIZONA__bt__true;
    }

    return;
}

// copy buffer backwards
void ARIZONA__copy__buffer__backwards(ARIZONA__buffer source, ARIZONA__buffer destination, ARIZONA__bt* error) {
    // check for invalid buffer
    if (ARIZONA__calculate__are_buffers_same_size(source, destination) == ARIZONA__bt__true && source.start <= source.end  && destination.start <= destination.end) {
        // copy buffer
        for (ARIZONA__length byte_index = (ARIZONA__length)(destination.end - destination.start) + 1; byte_index > 0; byte_index--) {
            // copy byte
            ((ARIZONA__u8*)destination.start)[byte_index - 1] = ((ARIZONA__u8*)source.start)[byte_index - 1];
        }
    } else {
        // set error
        *error = ARIZONA__bt__true;
    }

    return;
}

// create or open a buffer from a string literal (can either duplicate buffer or simply reference original) (can opt out of null termination)
ARIZONA__buffer ARIZONA__open__buffer_from_string(u8* string, ARIZONA__bt duplicate, ARIZONA__bt null_terminate) {
    ARIZONA__buffer output;
    ARIZONA__length length;

    // setup length
    length = 0;

    // get buffer length
    while (string[length] != 0) {
        length++;
    }

    // optionally append null termination
    if (null_terminate == ARIZONA__bt__true) {
        length++;
    }

    // reference or duplicate
    if (duplicate == ARIZONA__bt__true) {
        // attempt allocation
        output = ARIZONA__open__buffer(length);

        // check for null allocation
        if (output.start == ARIZONA__define__null_address) {
            // return empty buffer
            return output;
        }

        // copy buffer byte by byte
        for (ARIZONA__length byte_index = 0; byte_index < length; byte_index++) {
            // copy byte
            ((ARIZONA__u8*)output.start)[byte_index] = string[byte_index];
        }
    } else {
        // setup duplicate output
        output.start = string;
        output.end = string + length - 1;
    }

    return output;
}

// read buffer
ARIZONA__u64 ARIZONA__read__buffer(ARIZONA__address source, ARIZONA__length byte_amount) {
	ARIZONA__u64 output;

	// setup output
	output = 0;

	// read buffer
	for (ARIZONA__u64 byte_index = 0; byte_index < byte_amount; byte_index += 1) {
		// get byte
		((ARIZONA__u8*)&output)[byte_index] = ((ARIZONA__u8*)source)[byte_index];
	}

	// return output
	return output;
}

// write buffer
void ARIZONA__write__buffer(ARIZONA__u64 source, ARIZONA__length byte_amount, ARIZONA__address destination) {
	// write data to buffer
	for (ARIZONA__length byte_index = 0; byte_index < byte_amount; byte_index += 1) {
		// write byte
		((ARIZONA__u8*)destination)[byte_index] = ((ARIZONA__u8*)&source)[byte_index];
	}
	
	return;
}

// append null termination
ARIZONA__buffer ARIZONA__add__null_termination_to_file_path(ARIZONA__buffer file_path, ARIZONA__bt* error_occured) {
    ARIZONA__buffer output;

    // allocate buffer
    output = ARIZONA__open__buffer(ARIZONA__calculate__buffer_length(file_path) + 1);

    // copy buffer
    ARIZONA__copy__buffer(file_path, ARIZONA__create__buffer(output.start, output.end - 1), error_occured);

    // append null termination
    *((ARIZONA__character*)output.end) = 0;

    return output;
}

// create buffer from file
ARIZONA__buffer ARIZONA__move__file_to_buffer(ARIZONA__buffer file_path) {
	ARIZONA__buffer output;
	FILE* file_handle;
	ARIZONA__u64 file_size;
    ARIZONA__buffer null_terminated_file_path = file_path;
    ARIZONA__bt error_occured = ARIZONA__bt__false;

    // check for null termination
    if (*(ARIZONA__character*)file_path.end != 0) {
        // setup null termination
        null_terminated_file_path = ARIZONA__add__null_termination_to_file_path(file_path, &error_occured);
    }

	// open file
	file_handle = fopen((const char*)null_terminated_file_path.start, "rb");

	// check if the file opened
	if (file_handle == 0) {
		// if not, return empty buffer
		output = ARIZONA__create_null__buffer();

        goto quit_no_file_handle;
	}

	// get file size
	fseek(file_handle, 0, SEEK_END);
	file_size = ftell(file_handle);
	fseek(file_handle, 0, SEEK_SET);

	// allocate buffer
	output = ARIZONA__open__buffer(file_size);

	// check if buffer allocated
	if (output.start == ARIZONA__define__null_address) {
		// exit
        goto quit;
	}

	// read file into buffer
	fread(output.start, file_size, 1, file_handle);

    // return offset
    quit:

	// close file handle
	fclose(file_handle);

    // quit no file handle
    quit_no_file_handle:

    // close null file path if necessary
    if (*(ARIZONA__character*)file_path.end != 0) {
        ARIZONA__close__buffer(null_terminated_file_path);
    }

	// return buffer
	return output;
}

// create file from buffer
void ARIZONA__move__buffer_to_file(ARIZONA__bt* error, ARIZONA__buffer file_path, ARIZONA__buffer data) {
	FILE* file_handle;
    ARIZONA__buffer null_terminated_file_path = file_path;

    // check for null termination
    if (*(ARIZONA__character*)file_path.end != 0) {
        // setup null termination
        null_terminated_file_path = ARIZONA__add__null_termination_to_file_path(file_path, error);
    }

    // setup error to no error to start
    *error = ARIZONA__bt__false;

	// open file
	file_handle = fopen((const char*)null_terminated_file_path.start, "w+b");

	// check if the file opened
	if (file_handle == 0) {
		// if not, return error
        *error = ARIZONA__bt__true;

		goto quit;
	}

	// write buffer to file
	fwrite(data.start, ARIZONA__calculate__buffer_length(data), 1, file_handle);

	// close file handle
	fclose(file_handle);

    // exit offset
    quit:

    // close null file path if necessary
    if (*(ARIZONA__character*)file_path.end != 0) {
        ARIZONA__close__buffer(null_terminated_file_path);
    }

	// return
	return;
}

// delete a file
void ARIZONA__delete__file(ARIZONA__bt* error, ARIZONA__buffer file_path) {
    ARIZONA__buffer null_terminated_file_path = file_path;

    // check for null termination
    if (*(ARIZONA__character*)file_path.end != 0) {
        // setup null termination
        null_terminated_file_path = ARIZONA__add__null_termination_to_file_path(file_path, error);
    }

    // free file
    remove(null_terminated_file_path.start);

    // close null file path if necessary
    if (*(ARIZONA__character*)file_path.end != 0) {
        ARIZONA__close__buffer(null_terminated_file_path);
    }

    return;
}

// print buffer
void ARIZONA__print__buffer(ARIZONA__buffer buffer) {
    // print character by character
    for (ARIZONA__address character = buffer.start; character <= buffer.end; character += sizeof(ARIZONA__character)) {
        // print character
        putchar(*(ARIZONA__character*)character);
    }

    return;
}

/* List */
// list types
typedef ARIZONA__u64 ARIZONA__list_filled_index;
typedef ARIZONA__u64 ARIZONA__list_increase;

// list object
typedef struct ARIZONA__list {
    ARIZONA__buffer buffer;
    ARIZONA__list_filled_index filled_index;
    ARIZONA__list_increase increase;
} ARIZONA__list;

// create a list
ARIZONA__list ARIZONA__create__list(ARIZONA__buffer buffer, ARIZONA__list_filled_index filled_index, ARIZONA__list_increase increase) {
    ARIZONA__list output;

    // setup output
    output.buffer = buffer;
    output.filled_index = filled_index;
    output.increase = increase;

    return output;
}

// create a null list
ARIZONA__list ARIZONA__create_null__list() {
    // return empty list
    return ARIZONA__create__list(ARIZONA__create_null__buffer(), 0, 0);
}

// open a list
ARIZONA__list ARIZONA__open__list(ARIZONA__list_increase increase, ARIZONA__bt* error_occured) {
    ARIZONA__list output;
    ARIZONA__buffer allocation;

    // allocate list
    allocation = ARIZONA__open__buffer(increase);

    // check list validity
    if (allocation.start == ARIZONA__define__null_address) {
        // set error
        *error_occured = ARIZONA__bt__true;

        // return empty
        return ARIZONA__create_null__list();
    // list is valid
    } else {
        // set error to false
        *error_occured = ARIZONA__bt__false;
    }

    // setup output
    output.buffer = allocation;
    output.filled_index = 0;
    output.increase = increase;

    return output;
}

// destroy a list
void ARIZONA__close__list(ARIZONA__list list) {
    // free buffer
    ARIZONA__close__buffer(ARIZONA__create__buffer(list.buffer.start, list.buffer.end));

    return;
}

// expand a list
void ARIZONA__list__expand(ARIZONA__list* list, ARIZONA__bt* error_occured) {
    ARIZONA__list_filled_index new_size;
    ARIZONA__buffer new_allocation;

    // calculate new buffer size
    new_size = ((ARIZONA__u64)(*list).buffer.end - (ARIZONA__u64)(*list).buffer.start + 1) + (*list).increase;

    // request new memory
    new_allocation = ARIZONA__open__buffer(new_size);

    // check for failure
    if (new_allocation.start == ARIZONA__define__null_address) {
        // set error
        *error_occured = ARIZONA__bt__true;

        // return unmodified list
        return;
    }

    // copy old data to new list
    for (ARIZONA__list_filled_index i = 0; i < (*list).filled_index; i++) {
        // copy one byte
        ((ARIZONA__u8*)new_allocation.start)[i] = ((ARIZONA__u8*)(*list).buffer.start)[i];
    }

    // free old buffer
    ARIZONA__close__buffer((*list).buffer);

    // setup new list allocation
    (*list).buffer = new_allocation;

    return;
}

// request space for the list
void ARIZONA__list__request__space(ARIZONA__list* list, ARIZONA__byte_count byte_count, ARIZONA__bt* error_occured) {
    // expand the list until there is enough space
    while (((ARIZONA__u64)(*list).buffer.end - (ARIZONA__u64)(*list).buffer.start + 1) < ((*list).filled_index + byte_count)) {
        // expand the list
        ARIZONA__list__expand(list, error_occured);

        // check for error
        if (*error_occured == ARIZONA__bt__true) {
            // return last modified list
            return;
        }
    }

    return;
}

// add index to address
ARIZONA__address ARIZONA__calculate__address_from_buffer_index(ARIZONA__address start, ARIZONA__list_filled_index index) {
    return start + index;
}

// calculate the tip of the list
ARIZONA__address ARIZONA__calculate__list_current_address(ARIZONA__list* list) {
    return ARIZONA__calculate__address_from_buffer_index((*list).buffer.start, (*list).filled_index);
}

// calculate the current buffer
ARIZONA__buffer ARIZONA__calculate__list_current_buffer(ARIZONA__list* list) {
    return ARIZONA__create__buffer(((*list).buffer.start), ARIZONA__calculate__list_current_address(list) - 1);
}

// macro to create custom appender


// add a buffer to a list
void ARIZONA__list__append__buffer(ARIZONA__list* list, ARIZONA__buffer buffer, ARIZONA__bt* memory_error_occured) {
    // request space
    ARIZONA__list__request__space(list, sizeof(ARIZONA__buffer), memory_error_occured);

    // append data
    (*(ARIZONA__buffer*)ARIZONA__calculate__list_current_address(list)) = buffer;

    // increase fill
    (*list).filled_index += sizeof(ARIZONA__buffer);

    return;
}

// add a buffer's data to a list
void ARIZONA__list__append__buffer_data(ARIZONA__list* list, ARIZONA__buffer buffer, ARIZONA__bt* memory_error_occured) {
    ARIZONA__length buffer_length;
    ARIZONA__address buffer_old_end;

    // calculate buffer length
    buffer_length = ARIZONA__calculate__buffer_length(buffer);

    // request space
    ARIZONA__list__request__space(list, buffer_length, memory_error_occured);

    // calculate old buffer end
    buffer_old_end = (*list).buffer.start + (*list).filled_index - 1;

    // append data
    ARIZONA__copy__buffer(buffer, ARIZONA__create__buffer(buffer_old_end + 1, buffer_old_end + 1 + buffer_length - 1), memory_error_occured);

    // increase fill
    (*list).filled_index += buffer_length;

    return;
}

// add a list to a list
void ARIZONA__list__append__list(ARIZONA__list* list, ARIZONA__list data, ARIZONA__bt* memory_error_occured) {
    // request space
    ARIZONA__list__request__space(list, sizeof(ARIZONA__list), memory_error_occured);

    // append data
    (*(ARIZONA__list*)ARIZONA__calculate__list_current_address(list)) = data;

    // increase fill
    (*list).filled_index += sizeof(ARIZONA__list);

    return;
}

// remove a slice of data from a list
void ARIZONA__list__erase__space(ARIZONA__list* list, ARIZONA__list_filled_index range_start_index, ARIZONA__list_filled_index range_end_index) {
    ARIZONA__buffer old_right;
    ARIZONA__buffer new_right;
    ARIZONA__bt error;

    // get new right buffer
    old_right = ARIZONA__create__buffer(ARIZONA__calculate__address_from_buffer_index((*list).buffer.start, range_end_index), ARIZONA__calculate__list_current_address(list));
    new_right = ARIZONA__create__buffer(old_right.start - (range_end_index - range_start_index + 1), old_right.end - (range_end_index - range_start_index + 1));

    // move data from left to right filling in the gap
    ARIZONA__copy__buffer(old_right, new_right, &error);

    // should not happen but handled anyways
    if (error == ARIZONA__bt__true) {
        // tell user
        printf("Internal Error: Buffer could not erase data.\n");
    // buffer was clipped, change filled index
    } else {
        // change filled index
        (*list).filled_index -= range_end_index - range_start_index + 1;
    }

    return;
}

// check if two lists are filled up to the same amount
ARIZONA__bt ARIZONA__calculate__lists_have_same_fill_size(ARIZONA__list* a, ARIZONA__list* b) {
    return (ARIZONA__bt)((*a).filled_index == (*b).filled_index);
}

// take a list and make a standalone buffer
ARIZONA__buffer ARIZONA__list__open_buffer_from_list(ARIZONA__list* list, ARIZONA__bt* memory_error_occured) {
    ARIZONA__buffer output;

    // allocate output
    output = ARIZONA__open__buffer((*list).filled_index);

    // if buffer did not open
    if (ARIZONA__check__empty_buffer(output) == ARIZONA__bt__true) {
        // set error
        *memory_error_occured = ARIZONA__bt__true;
    // if buffer opened
    } else {
        // copy data from list to buffer
        ARIZONA__copy__buffer(ARIZONA__calculate__list_current_buffer(list), output, memory_error_occured);
    }

    return output;
}

// check if a list is uninitialized
ARIZONA__bt ARIZONA__check__empty_list(ARIZONA__list list) {
    return ARIZONA__check__empty_buffer(list.buffer);
}

/* Counted List */
// structure
typedef struct ARIZONA__counted_list {
    ARIZONA__list list;
    ARIZONA__length count;
} ARIZONA__counted_list;

// create structure
ARIZONA__counted_list ARIZONA__create__counted_list(ARIZONA__list list, ARIZONA__length count) {
    ARIZONA__counted_list output;

    // setup output
    output.list = list;
    output.count = count;

    return output;
}

// create null structure
ARIZONA__counted_list ARIZONA__create_null__counted_list() {
    // return empty
    return ARIZONA__create__counted_list(ARIZONA__create_null__list(), ARIZONA__define__zero_length);
}

// close counted list
void ARIZONA__close__counted_list(ARIZONA__counted_list counted_list) {
    // close internals
    ARIZONA__close__list(counted_list.list);

    return;
}

// open counted list
ARIZONA__counted_list ARIZONA__open__counted_list(ARIZONA__list_increase increase, ARIZONA__bt* error_occured) {
    return ARIZONA__create__counted_list(ARIZONA__open__list(increase, error_occured), 0);
}

/* Current */
// define
typedef ARIZONA__buffer ARIZONA__current;

// check if a current buffer is still valid
ARIZONA__bt ARIZONA__check__current_within_range(ARIZONA__current current) {
    return (current.start <= current.end);
}

// calculate a current buffer from a list // NOTE: buffer cannot be null or calculation fails!
ARIZONA__current ARIZONA__calculate__current_from_list_filled_index(ARIZONA__list* list) {
    return ARIZONA__create__buffer((*list).buffer.start, (*list).buffer.start + (*list).filled_index - 1);
}

// check for a character at a current
ARIZONA__bt ARIZONA__check__character_range_at_current(ARIZONA__current current, ARIZONA__character range_start, ARIZONA__character range_end) {
    return ((*(ARIZONA__character*)current.start) >= range_start) && ((*(ARIZONA__character*)current.start) <= range_end);
}

// calculate the amounnt of items in one list (assumes all items are same size!)
ARIZONA__list_filled_index ARIZONA__calculate__list_content_count(ARIZONA__list list, size_t item_size) {
    return list.filled_index / item_size;
}

/* Essentials */
ARIZONA__u64 ARIZONA__calculate__exponent(ARIZONA__u64 base, ARIZONA__u64 exponent) {
    ARIZONA__u64 output = 1;

    // if zero
    if (exponent == 0) {
        return output;
    }

    // calculate number
    while (exponent > 0) {
        // multiply
        output *= base;

        // next exponent
        exponent--;
    }

    return output;
}

// print tabs
void ARIZONA__print__tabs(ARIZONA__tab_count tab_count) {
    // print tabs
    while (tab_count > 0) {
        // print tab
        printf("|   ");

        // next tab
        tab_count--;
    }

    return;
}

// calculate character count for binary number to decimal string
ARIZONA__digit_count ARIZONA__calculate__digit_count(ARIZONA__u64 base, ARIZONA__u64 value) {
    // check for zero value
    if (value == 0) {
        return 1;
    }

    // check for invalid denominator
    if (base < 2) {
        return 0;
    }

    // calculate count
    // setup count
    ARIZONA__digit_count count = 0;

    // loop through bases
    while (value > 0) {
        // divide
        value /= base;

        // count
        count++;
    }

    return count;
}

// convert an integer into a base numbered number
ARIZONA__buffer ARIZONA__cast__integer_to_unsigned_text_value(ARIZONA__u64 value, ARIZONA__u64 base, ARIZONA__buffer digits, ARIZONA__bt direction /* false is lower to higher, true is higher to lower */) {
    // calculate digit count
    ARIZONA__digit_count digit_count = ARIZONA__calculate__digit_count(base, value);

    // allocate string
    ARIZONA__buffer output = ARIZONA__open__buffer(digit_count);

    // if lower to higher
    if (direction == ARIZONA__bt__false) {
        // for each character
        for (ARIZONA__digit_count digit_index = 0; digit_index < digit_count; digit_index++) {
            // calculate & write digit
            ((ARIZONA__u8*)output.start)[digit_index] = (value % base) + (*(ARIZONA__u8*)digits.start);

            // next digit
            value /= base;
        }
    }

    // if higher to lower
    if (direction == ARIZONA__bt__true) {
        // for each character
        for (ARIZONA__digit_count digit_index = digit_count; digit_index > 0; digit_index--) {
            // calculate & write digit
            ((ARIZONA__u8*)output.start)[digit_index - 1] = (value % base) + (*(ARIZONA__u8*)digits.start);

            // next digit
            value /= base;
        }
    }

    return output;
}

// cast integer to unsigned base 10 integer
ARIZONA__buffer ARIZONA__cast__integer_to_unsigned_base_10(ARIZONA__u64 value) {
    return ARIZONA__cast__integer_to_unsigned_text_value(value, 10, ARIZONA__open__buffer_from_string((u8*)"0123456789", ARIZONA__bt__false, ARIZONA__bt__false), ARIZONA__bt__true);
}

#endif
