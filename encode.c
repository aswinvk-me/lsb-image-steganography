#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status read_and_validate_encode_args(int argc, char *argv[], EncodeInfo *encInfo)
{
    if(argc <  4)
    {
        printf("Invalid number of arguments passed\n");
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
        printf("Invalid file extention!! (use .bmp file as 3rd argument)\n");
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
        printf("Invalid file extention!! (use .txt file as 4th argument)\n");
        return e_failure;
    }
    if(argv[4] == NULL)
    {
        encInfo->src_image_fname = malloc(sizeof("stego.bmp"));
        strcpy(encInfo->src_image_fname, "stego.bmp");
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
            printf("Invalid file extention!!(use .bmp file for 5th argument)\n");
            return e_failure;
        }
    }
    return e_success;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv, "-e"))
    {
        return e_encode;
    }
    else if(strcmp(argv, "-d"))
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) == e_success)
    {
        if(check_capacity(encInfo) == e_success)
        {
            if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
            {
                if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    if(encode_secret_file_extn_size(sizeof(encInfo->extn_secret_file), encInfo) == e_success)
                    {
                        if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                            {
                                if(encode_secret_file_data(encInfo) == e_success)
                                {
                                    if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
                                    {
                                        return e_success;
                                    }
                                    else
                                    {
                                        return e_failure;
                                    }
                                    return e_success;
                                }
                                else
                                {
                                    return e_failure;
                                }
                                return e_success;
                            }
                            else
                            {
                                return e_failure;
                            }
                            return e_success;
                        }
                        else
                        {
                            return e_failure;
                        }
                        return e_success;
                    }
                    else
                    {
                        return e_failure;
                    }
                    return e_success;
                }
                else
                {
                    return e_failure;
                }
                return e_success;
            }
            else
            {
                return e_failure;
            }
            return e_success;
        }
        else
        {
            return e_failure;
        }
        return e_success;
    }
    else
    {
        return e_failure;
    }

}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];
    fread(arr, 54, 1, fptr_src_image);
    fwirte(fptr_dest_image, 54, 1, arr);
}
Status check_capacity(EncodeInfo *encInfo)
{
    int encoding_things;
    if(encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image) == e_success)
    {
        encInfo -> secret_extn_size = strlen(encInfo -> extn_secret_file);
        if(encInfo -> size_secret_file = get_file_size(encInfo -> secret_fname) == e_success)
        {
            encoding_things = (sizeof(MAGIC_STRING) + sizeof(int) + encInfo -> secret_extn_size + sizeof(int) + encInfo -> size_secret_file)* 8;
        }
    }
    if(encoding_things <= encInfo -> image_capacity)
    {
        return e_success;
    }
    else
    {
        printf("Not enough capacity in bmp to contain secret file!!\n");
        return e_failure;
    }
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    
    if(encode_data_to_image(magic_string, strlen(magic_string), encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}



uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    return ftell(fptr);
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo -> fptr_src_image);
    if(encode_int_to_lsb(size, image_buffer) == e_success)
    {
        fwrite(image_buffer, 32, 1, encInfo -> fptr_stego_image);
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if(encode_data_to_image(encInfo -> extn_secret_file, strlen(encInfo -> extn_secret_file), encInfo -> fptr_src_image, encInfo -> fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo -> fptr_src_image);
    if(encode_int_to_lsb(file_size, image_buffer))
    {
        fwrite(image_buffer, 32, 1, encInfo -> fptr_stego_image);
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    fread(encInfo -> secret_data, encInfo -> size_secret_file, 1, encInfo -> fptr_secret);
    if(encode_data_to_image(encInfo -> secret_data, encInfo -> size_secret_file, encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
    {
        return e_success;
    }
}
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_src_image);
        if(encode_byte_to_lsb(data[i], image_buffer) == e_success)
        {
            fwrite(fptr_stego_image, 8, 1, image_buffer);
        }
        else
        {
            return e_failure;
        }
    }
    return e_success;
}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        if((image_buffer[i] >> i) & 1)
        {
            image_buffer[i] = image_buffer[i] | 1;
        }
        else
        {
            image_buffer[i] = image_buffer[i] & ~1;
        }
    }
    
}
Status encode_int_to_lsb(int size, char *image_buffer)
{
    for(int i = 0; i < 32; i++)
    {
        if((image_buffer[i] >> i) & 1)
        {
            image_buffer[i] = image_buffer[i] | 1;
        }
        else
        {
            image_buffer[i] = image_buffer[i] & ~1;
        }
    }
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;
    while(fread(buffer, 1, 1, fptr_src))
    {
        fwrite(buffer, 1, 1, fptr_dest);
    }
}