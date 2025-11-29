/*
Name: Aswin chandra M A
Date: 18/11/25
Description: LSB IMAGE STEGANOGRAPHY
*/

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char * argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    uint img_size;
    //check the operation is encode or decode
    int operation = check_operation_type(argc, argv);
    if(operation == e_encode)
    {
        //validate the argumentsStatus skip_bmp_header(DecodeInfo *decInfo)
        if(read_and_validate_encode_args(argc, argv, &encInfo) == e_failure)
        {
            exit(EXIT_FAILURE);
        }
        else
        {
            if(do_encoding(&encInfo) == e_success)
            {
                printf("#INFO >> Successfully encoded\n");
            }
            else
            {
                printf("Failed to encode\n");
            }
        }
    }
    else if(operation == e_decode)
    {
        if(argc >= 3)
        {
            if(read_and_validate_decode_args(argc, argv, &decInfo) == e_success)
            {
                if(do_decoding(&decInfo) == e_success)
                {
                    printf("#INFO >> Successfully decoded\n");
                }
                else
                {
                    printf("Failed to decode\n");
                }
            }
        }
    }
    else
    {
        printf("Unsupported operation\n");
    }

    return 0;
}
OperationType check_operation_type(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("\nINFO:Encoding : ./a.out -e <.bmp_file> <.text_file> [output file]\nINFO:Decoding: ./a.out  -d <.bmp_file> [output file]\n");
        return e_unsupported;
    }
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
Status read_and_validate_encode_args(int argc, char *argv[], EncodeInfo *encInfo)
{
    if(argc <  4)
    {
        printf("ERROR: Invalid number of arguments passed\n");
        return e_failure;
    }
    char*dot_bmp = strstr(argv[2], ".bmp");
    if(dot_bmp != NULL)
    {
        if(strcmp(dot_bmp, ".bmp") == 0)
        {
            encInfo->src_image_fname = malloc(sizeof(argv[2]));
            strcpy(encInfo->src_image_fname, argv[2]);
        }
    }
    else
    {
        printf("ERROR: Invalid file extention!! (use .bmp file as 3rd argument)\n");
        return e_failure;
    }
    char*dot_txt = strstr(argv[3], ".txt");
    if(dot_txt != NULL)
    {
        if(strcmp(dot_txt, ".txt") == 0)
        {
            encInfo->secret_fname = malloc(sizeof(argv[3]));
            strcpy(encInfo->secret_fname, argv[3]);
            strcpy(encInfo -> extn_secret_file, ".txt");
        }
    }
    else
    {
        printf("ERROR: Invalid file extention!! (use .txt file as 4th argument)\n");
        return e_failure;
    }
    if(argv[4] == NULL)
    {
        printf("#INFO >> No output file name passed. Giving default file name stego.bmp\n");
        encInfo->stego_image_fname = malloc(sizeof("stego.bmp"));
        strcpy(encInfo->stego_image_fname, "stego.bmp");
    }
    else
    {
        dot_bmp = strstr(argv[4], ".bmp");
        if(dot_bmp != NULL)
        {
            if(strcmp(dot_bmp, ".bmp") == 0)
            {
                encInfo->stego_image_fname = malloc(sizeof(argv[4])); 
                strcpy(encInfo->stego_image_fname, argv[4]);
            }
           
        }
        else
        {
            printf("ERROR: Invalid file extention!!\n");
            return e_failure;
        }
    }
    return e_success;
}
Status read_and_validate_decode_args(int argc, char*argv[], DecodeInfo *decInfo)
{
        if (argc < 3 || argc > 4)
        {
            printf("ERROR: Invalid number of arguments passed\n");
            return e_failure;
        }
        char*dot_bmp = strstr(argv[2], ".bmp");
        if(dot_bmp != NULL)
        {
            if(strcmp(dot_bmp, ".bmp") == 0)
            {
                decInfo-> output_image_fname = malloc(sizeof(argv[2]));
                strcpy(decInfo-> output_image_fname, argv[2]);
            }
        }
		else
		{
			printf("ERROR: Not a .bmp file.\n");
			return e_failure;
		}
		if(argv[3] != NULL)
		{
            decInfo -> secret_fname = malloc(sizeof(argv[3]));
			strcpy(decInfo -> secret_fname, argv[3]);
		}
		else
		{
            printf("#INFO >> No ouput file name mentioned. Assigning default name 'output'\n");
            decInfo -> secret_fname = malloc(strlen("output"));
			strcpy(decInfo -> secret_fname, "output");
		}
		return e_success;
}
