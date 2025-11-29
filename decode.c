#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"

//decoding main function
Status do_decoding(DecodeInfo *decInfo)
{
	if(open_image_file(decInfo) != e_success)
	{
		printf("ERROR: Failed to open image file\n");
		return e_failure;
	}
	if(skip_bmp_header(decInfo) != e_success)
	{
		printf("ERROR: Failed to skip bmp header\n");
		return e_failure;
	}
	if(decode_magic_string(decInfo) != e_success)
	{
		printf("ERROR: Magic string not found\n");
		return e_failure;
	}
	if(decode_secret_file_extn_size(decInfo) != e_success)
	{
		printf("ERROR: Failed to decode secret file extention size\n");
		return e_failure;
	}
	if(decode_secret_file_extension(decInfo) != e_success)
	{
		printf("ERROR: Failed to decode secret file extention\n");
		return e_failure;
	}	
	if(decode_secret_file_size(decInfo) != e_success)
	{
		printf("ERROR: Failed to decode secret file size\n");
		return e_failure;						
	}
	if(decode_secret_file_data(decInfo) != e_success)
	{
		printf("ERROR: Failed to decode secret file data\n");
		return e_failure;
	}
	return e_success;
}

//opens image files
Status open_image_file(DecodeInfo *decInfo)
{
    // Src Image file
    decInfo->fptr_output_image = fopen(decInfo->output_image_fname, "rb");
    // Do Error handling
    if (decInfo->fptr_output_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_image_fname);

    	return e_failure;
    }

    // No failure return e_success
	printf("#INFO >> Opened image %s successfully\n", decInfo -> output_image_fname);
    return e_success;
}

//skip bmp_header
Status skip_bmp_header(DecodeInfo *decInfo)
{
	fseek(decInfo -> fptr_output_image, 54, SEEK_SET);
	printf("#INFO >> Skipped bmp header\n");
	return e_success;
}

// decodes magic string
Status decode_magic_string(DecodeInfo* decInfo)
{
	char magic_string[3];
	char image_buffer[8];
	for(int i = 0; i < 2; i++)
	{
		//read 8 byte from image_file
		fread(image_buffer, 8, 1, decInfo -> fptr_output_image);
		magic_string[i] = decode_byte_from_lsb(image_buffer);
	}
	magic_string[2] = '\0';
	
	if(strcmp(MAGIC_STRING, magic_string)== 0)
	{
		printf("#INFO >> Decoded Magic string successfully\n");
		return e_success;
	}
	return e_failure;
}

//decode secret file extention size
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    int size = 0;
    char size_buffer[32];
    fread(size_buffer, 32, 1, decInfo->fptr_output_image);
    decode_int_from_lsb(size_buffer, &size);
    decInfo -> secret_file_extn_size = size;
	printf("#INFO >> Decoded secret file extention size\n");
    return e_success;
}

//decode secret file extention
Status decode_secret_file_extension(DecodeInfo *decInfo)
{
    char buffer[8];
    int i;
    for (i = 0; i < decInfo -> secret_file_extn_size; i++)
    {
        fread(buffer, 8, 1, decInfo -> fptr_output_image);
        decInfo->secret_file_extn[i] = decode_byte_from_lsb(buffer);
    }
    decInfo->secret_file_extn[i] = '\0';

	//concatenate extn with secret filename
	strcat(decInfo -> secret_fname, decInfo -> secret_file_extn);
	decInfo -> fptr_secret = fopen(decInfo -> secret_fname, "wb");
	if(decInfo -> fptr_secret != NULL)
	{
		printf("#INFO >> Decoded secret file extention and opened file %s\n", decInfo -> secret_fname);
		return e_success;
	}
    
}

// decode secret file size
Status decode_secret_file_size(DecodeInfo *decInfo)
{
	int size = 0;
    char size_buffer[32];
    fread(size_buffer, 32, 1, decInfo->fptr_output_image);
    decode_int_from_lsb(size_buffer, &size);
    decInfo -> secret_file_size = size;
	printf("#INFO >> Decoded secret file size successfully\n");
    return e_success;
}

//decode secret file data
Status decode_secret_file_data(DecodeInfo *decInfo)
{
	char image_buffer[8];
	char data[1];
	for(int i = 0; i < decInfo -> secret_file_size; i++)
	{
		fread(image_buffer, 8, 1, decInfo -> fptr_output_image);
		data[0] = decode_byte_from_lsb(image_buffer);
		fwrite(data, 1, 1, decInfo -> fptr_secret);
	}
	printf("#INFO >> Decoded secret file data successfully\n");
	return e_success;
}

//decodes byte from lsb
char decode_byte_from_lsb(char *image_buffer)
{
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = ch | (image_buffer[i] & 1) << i;
    }
    return ch;
}

//decode integer from lsb
Status decode_int_from_lsb(char *image_buffer, int *size)
{
    uint size1 = 0;
    for (int i = 0; i < 32; i++)
    {
        size1 = size1 | (image_buffer[i] & 1) << i;
    }
    *size = size1;
    return e_success;
}