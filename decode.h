give macros needed, 
typedef struct _decodeInfo
{
	//members
	2charptrs
	2fptrs
	....
}decodeInfo;

Status read_and_validate_decode_args(int argc, char*argv[], decodeInfo *decInfo);

Status do_decoding(decodeInfo *decInfo);

Status open_image_file(decodeInfo *decInfo);

Status skip_bmp_header(.....);
Status decode_magic_string();

Status decode_secret_file_extn_size(const char *file_extn, decodeInfo *decInfo);



Status decode_secret_file_extension(long file_size, EncodeInfo *encInfo);

Status decode_secret_file_size(long file_size, EncodeInfo *encInfo);

Status decode_secret_file_data(EncodeInfo *encInfo);

Status decode_byte_from_lsb(....);

Status decode_int_from_lsb(....);