#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types
/* 
 * Structure to store information required for decoding secret data from stego image file
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    //Stego Image Info
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char image_data[MAX_IMAGE_BUF_SIZE];
    char d_magic[20];
    long int extn_size;
    char secret_file_extn[20];
    long int secret_file_size;

    //Secret File Info
    char *output_fname;
    FILE *fptr_output_file;

    char magic[20];
    long int d_magic_size;

}DecodeInfo;

/* Decoding function prototype */

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *deInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *deInfo);

/* Get File pointers for i/p and o/p files */
Status open_files_de(DecodeInfo *deInfo);

/* Store Magic String */
Status decode_magic_string(DecodeInfo *deInfo);

Status decode_data_from_image(char *data,long int size, DecodeInfo *deInfo);

/*decode magic string size*/
Status decode_magic_string_size(DecodeInfo*deInfo);

/* decode secret file extenstion size*/ 
Status decode_secret_file_extn_size(DecodeInfo *deInfo);

/* decode secret file extenstion */ 
Status decode_secret_file_extn(DecodeInfo *deInfo);

/* decode secret file size */
Status decode_secret_file_size(DecodeInfo*deInfo);

/* decode secret file data*/
Status decode_secret_file_data(DecodeInfo*deInfo);

Status decode_byte_from_lsb(char *data, char *image_buffer);

Status decode_size_from_lsb(long int *size,DecodeInfo*deInfo);




#endif