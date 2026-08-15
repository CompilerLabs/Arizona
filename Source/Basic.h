#ifndef ARIZONA__Basic
#define ARIZONA__Basic

/* Include */
// C
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

/* Define */
// types
typedef uint8_t BASIC__U8;
typedef uint16_t BASIC__U16;
typedef uint32_t BASIC__U32;
typedef uint64_t BASIC__U64;
typedef int8_t BASIC__S8;
typedef int16_t BASIC__S16;
typedef int32_t BASIC__S32;
typedef int64_t BASIC__S64;

// aliases
typedef BASIC__U8 u8;
typedef BASIC__U16 u16;
typedef BASIC__U32 u32;
typedef BASIC__U64 u64;
typedef BASIC__S8 s8;
typedef BASIC__S16 s16;
typedef BASIC__S32 s32;
typedef BASIC__S64 s64;

// pointers
typedef void* BASIC__Address;
#define BASIC__Define__NullAddress 0
#define BASIC__Define__NullFlag 0

// general
typedef BASIC__U8 BASIC__Character;
typedef BASIC__U64 BASIC__FileIndex;
typedef BASIC__U64 BASIC__LineNumber;
typedef BASIC__U64 BASIC__CharacterIndex;
typedef BASIC__U64 BASIC__TabCount;
typedef BASIC__U64 BASIC__Length;
typedef BASIC__U64 BASIC__BitCount;
typedef BASIC__U64 BASIC__ByteCount;
typedef BASIC__U64 BASIC__DigitCount;
#define BASIC__Define__BitsInByte 8
#define BASIC__Define__ZeroLength 0

// boolean type
typedef enum BASIC__BT {
	BASIC__BT__False = 0,
	BASIC__BT__True = 1,
	BASIC__BT__COUNT = 2,
} BASIC__BT;

// file index
#define BASIC__Define__NullFileIndexID -1

/* Allocation */
// return memory to OS
void BASIC__Close__Allocation(BASIC__Address start, BASIC__Address end) {
	// do useless operation to quiet compiler
	end = end;

	// return memory
	free(start);

	return;
}

// ask OS for memory
BASIC__Address BASIC__Open__Allocation(BASIC__Length length) {
	// return allocation
	return (BASIC__Address)malloc(length);
}

/* Buffer */
// buffer
typedef struct BASIC__Buffer {
	BASIC__Address start;
	BASIC__Address end;
} BASIC__Buffer;

// close buffer
void BASIC__Close__Buffer(BASIC__Buffer buffer) {
	// close allocation
	BASIC__Close__Allocation(buffer.start, buffer.end);

	return;
}

// create buffer to have specific exact contents
BASIC__Buffer BASIC__Create__Buffer(BASIC__Address start, BASIC__Address end) {
	BASIC__Buffer output;

	// setup output
	output.start = start;
	output.end = end;

	return output;
}

// create buffer in it's standard null setup
BASIC__Buffer BASIC__CreateNull__Buffer() {
	// return standard null buffer
	return BASIC__Create__Buffer(BASIC__Define__NullAddress, BASIC__Define__NullAddress);
}

// calculate buffer length
BASIC__Length BASIC__Calculate__BufferLength(BASIC__Buffer buffer) {
    return (BASIC__Length)((u8*)buffer.end - (u8*)buffer.start) + 1;
}

// check to see if the pointers in the buffers are equal
BASIC__BT BASIC__Calculate__BufferAddressesEqual(BASIC__Buffer a, BASIC__Buffer b) {
    return (BASIC__BT)((a.start == b.start) && (a.end == b.end));
}

// check to see if the contents in the buffers are identical
BASIC__BT BASIC__Calculate__BufferContentsEqual(BASIC__Buffer a, BASIC__Buffer b) {
    // check if names are same length
    if (BASIC__Calculate__BufferLength(a) != BASIC__Calculate__BufferLength(b)) {
        // not same length so not identical
        return BASIC__BT__False;
    }

    // get pointers
    BASIC__Address a_current = a.start;
    BASIC__Address b_current = b.start;

    // check each character
    while (a_current <= a.end) {
        // check character
        if (*(BASIC__Character*)a_current != *(BASIC__Character*)b_current) {
            // character not identical, string not identical
            return BASIC__BT__False;
        }

        // next characters
        a_current += sizeof(BASIC__Character);
        b_current += sizeof(BASIC__Character);
    }

    // no issues found, buffers are identical
    return BASIC__BT__True;
}

BASIC__BT BASIC__Calculate__BufferStartsWithBuffer(BASIC__Buffer searching_in, BASIC__Buffer searching_for) {
    // ensure search is larger than the buffer
    if (BASIC__Calculate__BufferLength(searching_in) < BASIC__Calculate__BufferLength(searching_for)) {
        // not bigger or equal, thus impossible to contain
        return BASIC__BT__False;
    }

    return BASIC__Calculate__BufferContentsEqual(searching_for, BASIC__Create__Buffer(searching_in.start, searching_in.start + BASIC__Calculate__BufferLength(searching_for) - 1));
}

// calculate buffer contains range
BASIC__BT BASIC__Calculate__BufferRangeInBufferRangeInclusive(BASIC__Buffer outside, BASIC__Buffer inside) {
    // return calculation
    return (BASIC__BT)((outside.start <= inside.start) && (outside.end >= inside.end));
}

// check to see if it is an empty buffer
BASIC__BT BASIC__Check__EmptyBuffer(BASIC__Buffer buffer) {
    // return calculation
    return (BASIC__BT)(buffer.start == BASIC__Define__NullAddress);
}

// open buffer
BASIC__Buffer BASIC__Open__Buffer(BASIC__Length length) {
	BASIC__Buffer output;

	// attempt allocation
	output.start = BASIC__Open__Allocation(length);

	// set end of buffer according to allocation success
	if (output.start != BASIC__Define__NullAddress) {
		output.end = (BASIC__Address)((((BASIC__U64)output.start) + length) - 1);
	} else {
		output.end = BASIC__Define__NullAddress;
	}

	return output;
}

// check if buffers are the same size
BASIC__BT BASIC__Calculate__AreBuffersSameSize(BASIC__Buffer a, BASIC__Buffer b) {
    // return calculation
    return (BASIC__BT)((a.end - a.start) == (b.end - b.start));
}

// copy buffer
void BASIC__Copy__Buffer(BASIC__Buffer source, BASIC__Buffer destination, BASIC__BT* error) {
    // check for invalid buffer
    if (BASIC__Calculate__AreBuffersSameSize(source, destination) == BASIC__BT__True && source.start <= source.end && destination.start <= destination.end) {
        // copy buffer
        for (BASIC__Length byte_index = 0; byte_index < (BASIC__Length)(destination.end - destination.start) + 1; byte_index++) {
            // copy byte
            ((BASIC__U8*)destination.start)[byte_index] = ((BASIC__U8*)source.start)[byte_index];
        }
    } else {
        // set error
        *error = BASIC__BT__True;
    }

    return;
}

// copy buffer backwards
void BASIC__Copy__Buffer__Backwards(BASIC__Buffer source, BASIC__Buffer destination, BASIC__BT* error) {
    // check for invalid buffer
    if (BASIC__Calculate__AreBuffersSameSize(source, destination) == BASIC__BT__True && source.start <= source.end  && destination.start <= destination.end) {
        // copy buffer
        for (BASIC__Length byte_index = (BASIC__Length)(destination.end - destination.start) + 1; byte_index > 0; byte_index--) {
            // copy byte
            ((BASIC__U8*)destination.start)[byte_index - 1] = ((BASIC__U8*)source.start)[byte_index - 1];
        }
    } else {
        // set error
        *error = BASIC__BT__True;
    }

    return;
}

// create or open a buffer from a string literal (can either duplicate buffer or simply reference original) (can opt out of null termination)
BASIC__Buffer BASIC__Open__BufferFromString(u8* string, BASIC__BT duplicate, BASIC__BT null_terminate) {
    BASIC__Buffer output;
    BASIC__Length length;

    // setup length
    length = 0;

    // get buffer length
    while (string[length] != 0) {
        length++;
    }

    // optionally append null termination
    if (null_terminate == BASIC__BT__True) {
        length++;
    }

    // reference or duplicate
    if (duplicate == BASIC__BT__True) {
        // attempt allocation
        output = BASIC__Open__Buffer(length);

        // check for null allocation
        if (output.start == BASIC__Define__NullAddress) {
            // return empty buffer
            return output;
        }

        // copy buffer byte by byte
        for (BASIC__Length byte_index = 0; byte_index < length; byte_index++) {
            // copy byte
            ((BASIC__U8*)output.start)[byte_index] = string[byte_index];
        }
    } else {
        // setup duplicate output
        output.start = string;
        output.end = string + length - 1;
    }

    return output;
}

// read buffer
BASIC__U64 BASIC__Read__Buffer(BASIC__Address source, BASIC__Length byte_amount) {
	BASIC__U64 output;

	// setup output
	output = 0;

	// read buffer
	for (BASIC__U64 byte_index = 0; byte_index < byte_amount; byte_index += 1) {
		// get byte
		((BASIC__U8*)&output)[byte_index] = ((BASIC__U8*)source)[byte_index];
	}

	// return output
	return output;
}

// write buffer
void BASIC__Write__Buffer(BASIC__U64 source, BASIC__Length byte_amount, BASIC__Address destination) {
	// write data to buffer
	for (BASIC__Length byte_index = 0; byte_index < byte_amount; byte_index += 1) {
		// write byte
		((BASIC__U8*)destination)[byte_index] = ((BASIC__U8*)&source)[byte_index];
	}
	
	return;
}

// append null termination
BASIC__Buffer BASIC__Add__NullTerminationToFilePath(BASIC__Buffer file_path, BASIC__BT* error_occured) {
    BASIC__Buffer output;

    // allocate buffer
    output = BASIC__Open__Buffer(BASIC__Calculate__BufferLength(file_path) + 1);

    // copy buffer
    BASIC__Copy__Buffer(file_path, BASIC__Create__Buffer(output.start, output.end - 1), error_occured);

    // append null termination
    *((BASIC__Character*)output.end) = 0;

    return output;
}

// create buffer from file
BASIC__Buffer BASIC__Move__FileToBuffer(BASIC__Buffer file_path) {
	BASIC__Buffer output;
	FILE* file_handle;
	BASIC__U64 file_size;
    BASIC__Buffer null_terminated_file_path = file_path;
    BASIC__BT error_occured = BASIC__BT__False;

    // check for null termination
    if (*(BASIC__Character*)file_path.end != 0) {
        // setup null termination
        null_terminated_file_path = BASIC__Add__NullTerminationToFilePath(file_path, &error_occured);
    }

	// open file
	file_handle = fopen((const char*)null_terminated_file_path.start, "rb");

	// check if the file opened
	if (file_handle == 0) {
		// if not, return empty buffer
		output = BASIC__CreateNull__Buffer();

        goto quit_no_file_handle;
	}

	// get file size
	fseek(file_handle, 0, SEEK_END);
	file_size = ftell(file_handle);
	fseek(file_handle, 0, SEEK_SET);

	// allocate buffer
	output = BASIC__Open__Buffer(file_size);

	// check if buffer allocated
	if (output.start == BASIC__Define__NullAddress) {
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
    if (*(BASIC__Character*)file_path.end != 0) {
        BASIC__Close__Buffer(null_terminated_file_path);
    }

	// return buffer
	return output;
}

// create file from buffer
void BASIC__Move__BufferToFile(BASIC__BT* error, BASIC__Buffer file_path, BASIC__Buffer data) {
	FILE* file_handle;
    BASIC__Buffer null_terminated_file_path = file_path;

    // check for null termination
    if (*(BASIC__Character*)file_path.end != 0) {
        // setup null termination
        null_terminated_file_path = BASIC__Add__NullTerminationToFilePath(file_path, error);
    }

    // setup error to no error to start
    *error = BASIC__BT__False;

	// open file
	file_handle = fopen((const char*)null_terminated_file_path.start, "w+b");

	// check if the file opened
	if (file_handle == 0) {
		// if not, return error
        *error = BASIC__BT__True;

		goto quit;
	}

	// write buffer to file
	fwrite(data.start, BASIC__Calculate__BufferLength(data), 1, file_handle);

	// close file handle
	fclose(file_handle);

    // exit offset
    quit:

    // close null file path if necessary
    if (*(BASIC__Character*)file_path.end != 0) {
        BASIC__Close__Buffer(null_terminated_file_path);
    }

	// return
	return;
}

// delete a file
void BASIC__Delete__File(BASIC__BT* error, BASIC__Buffer file_path) {
    BASIC__Buffer null_terminated_file_path = file_path;

    // check for null termination
    if (*(BASIC__Character*)file_path.end != 0) {
        // setup null termination
        null_terminated_file_path = BASIC__Add__NullTerminationToFilePath(file_path, error);
    }

    // free file
    remove(null_terminated_file_path.start);

    // close null file path if necessary
    if (*(BASIC__Character*)file_path.end != 0) {
        BASIC__Close__Buffer(null_terminated_file_path);
    }

    return;
}

// print buffer
void BASIC__Print__Buffer(BASIC__Buffer buffer) {
    // print character by character
    for (BASIC__Address character = buffer.start; character <= buffer.end; character += sizeof(BASIC__Character)) {
        // print character
        putchar(*(BASIC__Character*)character);
    }

    return;
}

/* List */
// list types
typedef BASIC__U64 BASIC__ListFilledIndex;
typedef BASIC__U64 BASIC__ListIncrease;

// list object
typedef struct BASIC__List {
    BASIC__Buffer buffer;
    BASIC__ListFilledIndex filled_index;
    BASIC__ListIncrease increase;
} BASIC__List;

// create a list
BASIC__List BASIC__Create__List(BASIC__Buffer buffer, BASIC__ListFilledIndex filled_index, BASIC__ListIncrease increase) {
    BASIC__List output;

    // setup output
    output.buffer = buffer;
    output.filled_index = filled_index;
    output.increase = increase;

    return output;
}

// create a null list
BASIC__List BASIC__CreateNull__List() {
    // return empty list
    return BASIC__Create__List(BASIC__CreateNull__Buffer(), 0, 0);
}

// open a list
BASIC__List BASIC__Open__List(BASIC__ListIncrease increase, BASIC__BT* error_occured) {
    BASIC__List output;
    BASIC__Buffer allocation;

    // allocate list
    allocation = BASIC__Open__Buffer(increase);

    // check list validity
    if (allocation.start == BASIC__Define__NullAddress) {
        // set error
        *error_occured = BASIC__BT__True;

        // return empty
        return BASIC__CreateNull__List();
    // list is valid
    } else {
        // set error to false
        *error_occured = BASIC__BT__False;
    }

    // setup output
    output.buffer = allocation;
    output.filled_index = 0;
    output.increase = increase;

    return output;
}

// destroy a list
void BASIC__Close__List(BASIC__List list) {
    // free buffer
    BASIC__Close__Buffer(BASIC__Create__Buffer(list.buffer.start, list.buffer.end));

    return;
}

// expand a list
void BASIC__List__Expand(BASIC__List* list, BASIC__BT* error_occured) {
    BASIC__ListFilledIndex new_size;
    BASIC__Buffer new_allocation;

    // calculate new buffer size
    new_size = ((BASIC__U64)(*list).buffer.end - (BASIC__U64)(*list).buffer.start + 1) + (*list).increase;

    // request new memory
    new_allocation = BASIC__Open__Buffer(new_size);

    // check for failure
    if (new_allocation.start == BASIC__Define__NullAddress) {
        // set error
        *error_occured = BASIC__BT__True;

        // return unmodified list
        return;
    }

    // copy old data to new list
    for (BASIC__ListFilledIndex i = 0; i < (*list).filled_index; i++) {
        // copy one byte
        ((BASIC__U8*)new_allocation.start)[i] = ((BASIC__U8*)(*list).buffer.start)[i];
    }

    // free old buffer
    BASIC__Close__Buffer((*list).buffer);

    // setup new list allocation
    (*list).buffer = new_allocation;

    return;
}

// request space for the list
void BASIC__List__Request__Space(BASIC__List* list, BASIC__ByteCount byte_count, BASIC__BT* error_occured) {
    // expand the list until there is enough space
    while (((BASIC__U64)(*list).buffer.end - (BASIC__U64)(*list).buffer.start + 1) < ((*list).filled_index + byte_count)) {
        // expand the list
        BASIC__List__Expand(list, error_occured);

        // check for error
        if (*error_occured == BASIC__BT__True) {
            // return last modified list
            return;
        }
    }

    return;
}

// add index to address
BASIC__Address BASIC__Calculate__AddressFromBufferIndex(BASIC__Address start, BASIC__ListFilledIndex index) {
    return start + index;
}

// calculate the tip of the list
BASIC__Address BASIC__Calculate__ListCurrentAddress(BASIC__List* list) {
    return BASIC__Calculate__AddressFromBufferIndex((*list).buffer.start, (*list).filled_index);
}

// calculate the current buffer
BASIC__Buffer BASIC__Calculate__ListCurrentBuffer(BASIC__List* list) {
    return BASIC__Create__Buffer(((*list).buffer.start), BASIC__Calculate__ListCurrentAddress(list) - 1);
}

// add a buffer to a list
void BASIC__List__Append__Buffer(BASIC__List* list, BASIC__Buffer buffer, BASIC__BT* memory_error_occured) {
    // request space
    BASIC__List__Request__Space(list, sizeof(BASIC__Buffer), memory_error_occured);

    // append data
    (*(BASIC__Buffer*)BASIC__Calculate__ListCurrentAddress(list)) = buffer;

    // increase fill
    (*list).filled_index += sizeof(BASIC__Buffer);

    return;
}

// add a buffer's data to a list
void BASIC__List__Append__BufferData(BASIC__List* list, BASIC__Buffer buffer, BASIC__BT* memory_error_occured) {
    BASIC__Length buffer_length;
    BASIC__Address buffer_old_end;

    // calculate buffer length
    buffer_length = BASIC__Calculate__BufferLength(buffer);

    // request space
    BASIC__List__Request__Space(list, buffer_length, memory_error_occured);

    // calculate old buffer end
    buffer_old_end = (*list).buffer.start + (*list).filled_index - 1;

    // append data
    BASIC__Copy__Buffer(buffer, BASIC__Create__Buffer(buffer_old_end + 1, buffer_old_end + 1 + buffer_length - 1), memory_error_occured);

    // increase fill
    (*list).filled_index += buffer_length;

    return;
}

// add a list to a list
void BASIC__List__Append__List(BASIC__List* list, BASIC__List data, BASIC__BT* memory_error_occured) {
    // request space
    BASIC__List__Request__Space(list, sizeof(BASIC__List), memory_error_occured);

    // append data
    (*(BASIC__List*)BASIC__Calculate__ListCurrentAddress(list)) = data;

    // increase fill
    (*list).filled_index += sizeof(BASIC__List);

    return;
}

// remove a slice of data from a list
void BASIC__List__Erase__Space(BASIC__List* list, BASIC__ListFilledIndex range_start_index, BASIC__ListFilledIndex range_end_index) {
    BASIC__Buffer old_right;
    BASIC__Buffer new_right;
    BASIC__BT error;

    // get new right buffer
    old_right = BASIC__Create__Buffer(BASIC__Calculate__AddressFromBufferIndex((*list).buffer.start, range_end_index), BASIC__Calculate__ListCurrentAddress(list));
    new_right = BASIC__Create__Buffer(old_right.start - (range_end_index - range_start_index + 1), old_right.end - (range_end_index - range_start_index + 1));

    // move data from left to right filling in the gap
    BASIC__Copy__Buffer(old_right, new_right, &error);

    // should not happen but handled anyways
    if (error == BASIC__BT__True) {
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
BASIC__BT BASIC__Calculate__ListsHaveSameFillSize(BASIC__List* a, BASIC__List* b) {
    return (BASIC__BT)((*a).filled_index == (*b).filled_index);
}

// take a list and make a standalone buffer
BASIC__Buffer BASIC__List__OpenBufferFromList(BASIC__List* list, BASIC__BT* memory_error_occured) {
    BASIC__Buffer output;

    // allocate output
    output = BASIC__Open__Buffer((*list).filled_index);

    // if buffer did not open
    if (BASIC__Check__EmptyBuffer(output) == BASIC__BT__True) {
        // set error
        *memory_error_occured = BASIC__BT__True;
    // if buffer opened
    } else {
        // copy data from list to buffer
        BASIC__Copy__Buffer(BASIC__Calculate__ListCurrentBuffer(list), output, memory_error_occured);
    }

    return output;
}

// check if a list is uninitialized
BASIC__BT BASIC__Check__EmptyList(BASIC__List list) {
    return BASIC__Check__EmptyBuffer(list.buffer);
}

/* Counted List */
// structure
typedef struct BASIC__CountedList {
    BASIC__List list;
    BASIC__Length count;
} BASIC__CountedList;

// create structure
BASIC__CountedList BASIC__Create__CountedList(BASIC__List list, BASIC__Length count) {
    BASIC__CountedList output;

    // setup output
    output.list = list;
    output.count = count;

    return output;
}

// create null structure
BASIC__CountedList BASIC__CreateNull__CountedList() {
    // return empty
    return BASIC__Create__CountedList(BASIC__CreateNull__List(), BASIC__Define__ZeroLength);
}

// close counted list
void BASIC__Close__CountedList(BASIC__CountedList counted_list) {
    // close internals
    BASIC__Close__List(counted_list.list);

    return;
}

// open counted list
BASIC__CountedList BASIC__Open__CountedList(BASIC__ListIncrease increase, BASIC__BT* error_occured) {
    return BASIC__Create__CountedList(BASIC__Open__List(increase, error_occured), 0);
}

/* Current */
// define
typedef BASIC__Buffer BASIC__Current;

// check if a current buffer is still valid
BASIC__BT BASIC__Check__CurrentWithinRange(BASIC__Current current) {
    return (current.start <= current.end);
}

// calculate a current buffer from a list // NOTE: buffer cannot be null or calculation fails!
BASIC__Current BASIC__Calculate__CurrentFromListFilledIndex(BASIC__List* list) {
    return BASIC__Create__Buffer((*list).buffer.start, (*list).buffer.start + (*list).filled_index - 1);
}

// check for a character at a current
BASIC__BT BASIC__Check__CharacterRangeAtCurrent(BASIC__Current current, BASIC__Character range_start, BASIC__Character range_end) {
    return ((*(BASIC__Character*)current.start) >= range_start) && ((*(BASIC__Character*)current.start) <= range_end);
}

// calculate the amounnt of items in one list (assumes all items are same size!)
BASIC__ListFilledIndex BASIC__Calculate__ListContentCount(BASIC__List list, size_t item_size) {
    return list.filled_index / item_size;
}

/* Essentials */
BASIC__U64 BASIC__Calculate__Exponent(BASIC__U64 base, BASIC__U64 exponent) {
    BASIC__U64 output = 1;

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
void BASIC__Print__Tabs(BASIC__TabCount tab_count) {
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
BASIC__DigitCount BASIC__Calculate__DigitCount(BASIC__U64 base, BASIC__U64 value) {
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
    BASIC__DigitCount count = 0;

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
BASIC__Buffer BASIC__Cast__IntegerToUnsignedTextValue(BASIC__U64 value, BASIC__U64 base, BASIC__Buffer digits, BASIC__BT direction /* false is lower to higher, true is higher to lower */) {
    // calculate digit count
    BASIC__DigitCount digit_count = BASIC__Calculate__DigitCount(base, value);

    // allocate string
    BASIC__Buffer output = BASIC__Open__Buffer(digit_count);

    // if lower to higher
    if (direction == BASIC__BT__False) {
        // for each character
        for (BASIC__DigitCount digit_index = 0; digit_index < digit_count; digit_index++) {
            // calculate & write digit
            ((BASIC__U8*)output.start)[digit_index] = (value % base) + (*(BASIC__U8*)digits.start);

            // next digit
            value /= base;
        }
    }

    // if higher to lower
    if (direction == BASIC__BT__True) {
        // for each character
        for (BASIC__DigitCount digit_index = digit_count; digit_index > 0; digit_index--) {
            // calculate & write digit
            ((BASIC__U8*)output.start)[digit_index - 1] = (value % base) + (*(BASIC__U8*)digits.start);

            // next digit
            value /= base;
        }
    }

    return output;
}

// cast integer to unsigned base 10 integer
BASIC__Buffer BASIC__Cast__IntegerToUnsignedBase10(BASIC__U64 value) {
    return BASIC__Cast__IntegerToUnsignedTextValue(value, 10, BASIC__Open__BufferFromString((u8*)"0123456789", BASIC__BT__False, BASIC__BT__False), BASIC__BT__True);
}

#endif
