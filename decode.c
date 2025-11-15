#include <stdio.h>
#include "decode.h"
#include "types.h"
#include "common.h"
Status read_and_validate_decode_args(char*argv[], DecodeInfo *decInfo)
{
		if(strcmp(argv[2], ".bmp") == 0)
		{
			store argv in charptr for filename
		}
		else
		{
			print error
			return e_failure;
		}
		if(argv[3] is passsed)
		{
			store  in charptr for filename
		}
		else
		{
			store default filename in charptr without extn
		}
		return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
	if(open_image_file(decInfo) == e_success)
	{
		if(skip_bmp_header(decInfo) == e_success)
		{
			if(decode_magic_string(decInfo) == e_success)
			{
				if(decode_secret_
				
				
				
				
				
				
				
				
				
				
				
				
				
				
				
				
				
				
				
}

Status decode_magic_string(DecodeInfo* decInfo)
{
	char magic_string[3];
	for(i = 0; i < 2;i++)
	{
	//read 8 byte from image_file
	magic_string[i] = decode_byte_from_lsb(image_buffer);
	}
	magic_string[2] = '\0';
	if strcmp(MAGIC_STRING, magic_string)== 0)
	{
		return e_success;
	}
	return e_failure;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
	//int size_extn in structure
	//read 32 bytes from the stego imagae file
	//decode_int_from_lsb(image_buffer)
	//return e_success
	
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
	//char extn[size_of_exten + 1]
	//loop(size_of_exten times)
	//read 8 bytes from \the image
	//Extn[i] = decode_byte_from_lsb()
	//strore the '\0' at the end
	//concatinate the extn with secret filename
	//filename = output.txt
	//open the secret_output file in write mode
	//return e_success
}
Status decode_secret_data(DecodeInfo *decInfo)
{
	char ch;
	//loop sizeof secret mesage times
	//read 8 bytes from the image
	//ch = decode bytes from lsb function
	//write 1 byte in the output_secret_file
	return e_success;
}