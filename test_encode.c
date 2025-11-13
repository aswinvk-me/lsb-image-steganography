#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"

int main(int argc, char * argv[])
{
    EncodeInfo encInfo;
    decodeInfo decInfo;
    uint img_size;
    //check the operation is encode or decode
    if(check_operation_type(argv[1]) == e_encode)
    {
        //validate the arguments
        if(read_and_validate_encode_args(argc, argv, &encInfo) == e_failure)
        {
            exit(EXIT_FAILURE);
        }
        else
        {
            do_encoding();
        }
    }
    else if(check_operation_type(argv[1]) == e_decode)
    {
        if(argc >= 3)
        {
            read_and_validate_decode_args()
        }
    }
    else
    {
        printf("Unsupported Operation!!");

    }
    
    
    
    

    // Test open_files
    if (open_files(&encInfo) == e_failure)
    {
    	printf("ERROR: %s function failed\n", "open_files" );
    	return 1;
    }
    else
    {
    	printf("SUCCESS: %s function completed\n", "open_files" );
    }

    // Test get_image_size_for_bmp
    img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    printf("INFO: Image size = %u\n", img_size);

    return 0;
}

