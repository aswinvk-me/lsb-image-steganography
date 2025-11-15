#ifndef DECODE_H
#define DECODE_H
#include<stdio.h>
#include <stdlib.h>
#include "types.h" 
typedef struct _DecodeInfo
{
	//members
	char *src_image_fname;
    FILE *fptr_src_image;
	
	char *secret_fname;
    FILE *fptr_secret;
}DecodeInfo;

Status read_and_validate_decode_args(int argc, char*argv[], DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

Status open_image_file(DecodeInfo *decInfo);

Status skip_bmp_header(.....);
Status decode_magic_string();

Status decode_secret_file_extn_size(const char *file_extn, DecodeInfo *decInfo);



Status decode_secret_file_extension(long file_size, DecodeInfo *encInfo);

Status decode_secret_file_size(long file_size, DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);

Status decode_byte_from_lsb(....);

Status decode_int_from_lsb(....);

#endif