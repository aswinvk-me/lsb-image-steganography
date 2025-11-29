#ifndef DECODE_H
#define DECODE_H
#include<stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h" 
typedef struct _DecodeInfo
{
	//members
	char *output_image_fname;
    FILE *fptr_output_image;
	
	char *secret_fname;
    FILE *fptr_secret;
	char secret_file_extn[4];
	int secret_file_extn_size;
	int secret_file_size;
	int size_extn;
}DecodeInfo;

Status read_and_validate_decode_args(int argc, char*argv[], DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

Status open_image_file(DecodeInfo *decInfo);

Status skip_bmp_header(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);

Status decode_secret_file_extn_size(DecodeInfo *decInfo);



Status decode_secret_file_extension(DecodeInfo *encInfo);

Status decode_secret_file_size(DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);

char decode_byte_from_lsb(char *);
Status decode_int_from_lsb(char *, int *);

#endif