#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */
//encoding main function
Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo) != e_success)
    {
        printf("ERROR opening all files\n");
        return e_failure;    
    }
    if(check_capacity(encInfo) != e_success)
    {
        printf("ERROR: File doesn't have the capacity to encode secret file\n");
        return e_failure;  
    }
    if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("ERROR: Failed to copy bmp header\n");
        return e_failure;        
    }
    if(encode_magic_string(MAGIC_STRING, encInfo) != e_success)
    {
        printf("ERROR: Failed to encode magic string\n");
        return e_failure;         
    }
    if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) != e_success)
    {
        printf("ERROR: Failed to encode secret file extention size\n");
        return e_failure;             
    }
    if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
    {
        printf("ERROR: Failed to encode secret file extension\n");
        return e_failure;                    
    }
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        printf("ERROR: Failed to encode secret file size\n");
        return e_failure;                        
    }
    if(encode_secret_file_data(encInfo) != e_success)
    {
        printf("ERROR: Failed to encode secret data\n");
        return e_failure;                            
    }
    if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) != e_success)
    {
        printf("ERROR: Failed to copy remaining data\n");
        return e_failure;
    }
    return e_success;
}

//open files
Status open_files(EncodeInfo *encInfo)
{
    printf("#INFO >> Opening required files\n");
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }
    else
    {
        printf("#INFO >> Source image %s opened\n", encInfo->src_image_fname);
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    else
    {
        printf("#INFO >> Secret file %s opened\n", encInfo->secret_fname);
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    else
    {
        printf("#INFO >> Steged image %s, opened\n", encInfo->stego_image_fname);
    }

    // No failure return e_success
    return e_success;
}

//copy bmp header
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    fseek(fptr_src_image, 0, SEEK_SET);
    char arr[54];
    fread(arr, 54, 1, fptr_src_image);
    fwrite(arr, 54, 1, fptr_dest_image);
    printf("#INFO >> Copied bmp header\n");
    return e_success;
}

// check capacity of the bmp file to store the secret file
Status check_capacity(EncodeInfo *encInfo)
{
    printf("#INFO >> Checking for storage capacity\n");
    int encoding_things;
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);

        
        encInfo -> secret_extn_size = strlen(encInfo -> extn_secret_file);
        encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);
        
            
            encoding_things = (strlen(MAGIC_STRING) + sizeof(int) + encInfo -> secret_extn_size + sizeof(int) + encInfo -> size_secret_file)* 8;
        

    if(encoding_things <= encInfo -> image_capacity)
    {
        printf("#INFO >> File have sufficient capacity to store secret file\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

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
   // printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    //printf("height = %u\n", height);

    // Return image capacity
    printf("#INFO >> Checked bmp size\n");
    return width * height * 3;
}

//encode the magic string to the bmp
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    
    if(encode_data_to_image(magic_string, strlen(magic_string), encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
    {
        printf("#INFO >> Encoded magic string\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

//get the file size of the secret file
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    int n = ftell(fptr);
    fseek(fptr, 0, SEEK_SET);
    printf("#INFO >> Fetched secret file size\n");
    return n;
}

//encode secret file extention size to bmp
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo -> fptr_src_image);
    if(encode_int_to_lsb(size, image_buffer) == e_success)
    {
        fwrite(image_buffer, 32, 1, encInfo -> fptr_stego_image);
        printf("#INFO >> Encoded secret file extention size\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

// encode secret file extention to bmp
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if(encode_data_to_image(encInfo -> extn_secret_file, strlen(encInfo -> extn_secret_file), encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success)
    {
        printf("#INFO >> Encoded secret file extention\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

// encode secret file size to bmp
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer, 32, 1, encInfo -> fptr_src_image);
    if(encode_int_to_lsb(file_size, image_buffer) == e_success)
    {
        fwrite(image_buffer, 32, 1, encInfo -> fptr_stego_image);
        printf("#INFO >> Encoded secret file size\n");
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

// encode secret file data to bmp
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
       if(encode_data_to_image(&ch, 1, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure) 
       {
        return e_failure;
       }
    }
    
        return e_success;
}

//function to encode data
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_src_image);
        if(encode_byte_to_lsb(data[i], image_buffer) == e_success)
        {
            fwrite(image_buffer, 8, 1, fptr_stego_image);
        }
        else
        {
            printf("#INFO >> Failed to encode data to image\n");
            return e_failure;
        }
    }
    
    return e_success;
}

//function to encode one byte of secret to the lsb of 8 byte of image
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i = 0; i < 8; i++)
    {
        if((data >> i) & 1)
        {
            image_buffer[i] = image_buffer[i] | 1;  //set LSB
        }
        else
        {
            image_buffer[i] = image_buffer[i] & ~1;     //clear LSB
        }
    }
    return e_success;
}

//function to encode integers to the lsb
Status encode_int_to_lsb(int size, char *image_buffer)
{
    for (int i = 0; i < 32; i++)
    {
        if ((size >> i) & 1)
            image_buffer[i] |= 1;      // set LSB
        else
            image_buffer[i] &= ~1;     // clear LSB
    }
    return e_success;
}

//copy remaining image data to the stegged image
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[1];
    while(fread(buffer, 1, 1, fptr_src))
    {
        fwrite(buffer, 1, 1, fptr_dest);
    }
    printf("#INFO >> Copied remaining image_data to file\n");
    return e_success;
}