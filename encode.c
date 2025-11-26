#include<stdio.h>
#include<string.h>
#include "types.h"
#include "encode.h"

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //reading and validating each arguments of encoding
    //to check whether any of the arguments is missing
    if(argv[1] == NULL || argv[2] == NULL || argv[3] == NULL)
    {
        printf("Please enter the correct arguments...!\n");
        return e_failure;
    }
    //to check whether third argument is .bmp file
    if(strstr(argv[2],".bmp") != NULL)
    {
        printf(GREEN".bmp is present\n"RESET);
        encInfo -> src_image_fname = argv[2];
    }
    else
    {
        printf(RED".bmp is not present\n"RESET);
        return e_failure;
    }
    //to check whether fourth argument is txt file
    if(strstr(argv[3],".txt") != NULL)
    {
        printf(GREEN".txt is present\n"RESET);
        encInfo -> secret_fname = argv[3];
    }
    else
    {
        printf(RED".txt is not present\n"RESET);
        return e_failure;
    }
    //to check whether fifth argument is a bmp file 
    if(strstr(argv[4],".bmp") != NULL)
    {
        printf(GREEN"stego.bmp is present\n"RESET);
        encInfo -> stego_image_fname = argv[4];
    }
    else
    {
       encInfo -> stego_image_fname ="stego.bmp";
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //to open files
    if(open_files(encInfo) == e_success)
    {
        printf(GREEN"All the files are open successfully\n"RESET);
    }
    else
    {
        printf(RED"Files are not opened successfully\n"RESET);
        return e_failure;
    }

    if(check_capacity(encInfo) == e_success)
    {
        printf(GREEN"Check capacity is successfull\n"RESET);
    }
    else
    {
        printf(RED"Check capacity is un-successfull\n"RESET);
        return e_failure;
    }

    if(copy_bmp_header(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_success)
    {
        printf(GREEN"Header copied successfully\n"RESET);
    }
    else
    {
        printf(RED"Header is not copied successfully\n"RESET);
        return e_failure;
    }

    if(encode_magic_string_size(encInfo) == e_success)
    {
        printf(GREEN"Size of magic string encoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Size of magic string not encoded successfully\n"RESET);
        return e_failure;
    }

    if(encode_magic_string(encInfo) == e_success)
    {
    }
    else
    {
        return e_failure;
    }

    int size = strlen(strchr(encInfo -> secret_fname,'.')); //to get the size of extension of secret file

    //to encode size of secret file extension
    if(encode_size_to_lsb(size,encInfo) == e_success)
    {
        printf(GREEN"Size of extension encoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Size of extension not encoded successfully\n"RESET);
        return e_failure;
    }

    if(encode_secret_file_extn(strchr(encInfo -> secret_fname,'.'),encInfo) == e_success)
    {
        printf(GREEN"Secret file extension encoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Secret file extension not encoded successfully\n"RESET);
        return e_failure;
    }

    if(encode_secret_file_size(encInfo -> size_secret_file,encInfo) == e_success)
    {
        printf(GREEN"Size of secret file encoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Size of secret file not encoded successfully\n"RESET);
        return e_failure;
    }

    if(encode_secret_file_data(encInfo) == e_success)
    {
        printf(GREEN"Secret file data is encoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Secret file data not encoded successfully\n"RESET);
        return e_failure;
    } 

    if(copy_remaining_img_data(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_success)
    {
        printf(GREEN"Remaining data is copied\n"RESET);
    }
    else
    {
        printf(RED"Remaining data is not copied\n"RESET);
        return e_failure;
    }
    return e_success;
}

//to open files
Status open_files(EncodeInfo *encInfo)
{
    encInfo -> fptr_src_image = fopen(encInfo -> src_image_fname,"r"); //source image opened in read mode

    if(encInfo -> fptr_src_image == NULL)
    {
        printf(RED"Source file is not present\n"RESET);
        return e_failure;
    }

    encInfo -> fptr_secret = fopen(encInfo -> secret_fname,"r");

    if(encInfo -> fptr_secret == NULL)
    {
        printf(RED"Secret file is not present\n"RESET); //secret file openend in read mode
        return e_failure;
    }

    encInfo -> fptr_stego_image = fopen(encInfo -> stego_image_fname,"w"); //stego image file opened in write mode

    return e_success;

}

//to check whether the capacity of source image is greater than the data to be encoded in the image
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo -> fptr_src_image);

    encInfo -> size_secret_file = get_file_size(encInfo -> fptr_secret);

    printf("Enter the magic string : ");
    scanf("%[^\n]",encInfo -> magic);

    if(encInfo -> image_capacity > 32 + (strlen(encInfo -> magic) * 8 + 32 + 32 + 32 + encInfo -> size_secret_file * 8))
        return e_success;
    else
    {
        printf(RED"Image capacity failed\n"RESET);
        return e_failure;
    }
}

//to get the size of secret file
uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END); //to set the file pointer at the last character of the file
    return ftell(fptr);
}

//to get the size of the image file
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width,height;

    fseek(fptr_image,18,SEEK_SET); //skip 18 bytes

    fread(&width,4,1,fptr_image); //to read width

    //printf("width = %d\n",width);

    fread(&height,4,1,fptr_image); //to read height

    //printf("height = %d\n",height);

    return width * height * 3; //size = width * height * 3(no.of pixels per byte)

}

//to copy header section of source file to stego.bmp file
Status copy_bmp_header(FILE *fptr_src_image,FILE *fptr_dest_image)
{
    rewind(fptr_src_image);

    char buffer[54];

    fread(buffer,54,1,fptr_src_image); //read 54 header bytes from source file and write to stego file
    fwrite(buffer,54,1,fptr_dest_image);

    return e_success;   
}

//to encode size of magic string
Status encode_magic_string_size(EncodeInfo *encInfo)
{
    if(encode_size_to_lsb((strlen(encInfo -> magic)),encInfo) == e_success)
    {
        return e_success;
    } 
}

//to encode magic string
Status encode_magic_string(EncodeInfo *encInfo)
{
    if(encode_data_to_image(encInfo -> magic, strlen(encInfo -> magic),encInfo) == e_success)
    {
        printf(GREEN"Magic string is encoded\n"RESET);
    }
    else
    {
        printf(RED"Magic string is not encoded\n"RESET);
        return e_failure;
    }
    return e_success;
}

//to encode data to image 
Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    for(int i = 0;i < size;i++)
    {
        fread(encInfo -> image_data,8,1,encInfo -> fptr_src_image); //read 8 byte from source file to a buffer, size times

        encode_byte_to_lsb(data[i],encInfo -> image_data); //encode each byte
        
        fwrite(encInfo -> image_data,8,1,encInfo -> fptr_stego_image); //write each byte to the stego file
    }

    return e_success;
}

//encode each byte
Status encode_byte_to_lsb(char data,char *image_buffer)
{
    for(int i = 0;i < 8;i++)
    {
        image_buffer[i] =((image_buffer[i] & 0xFE) | (data & (1 << i))>>i); //encodes each bit of the data byte in the lsb bit of the image buffer 
                                                                            //by getting each bit of the data and storing it in the lsb bit of image buffer after clearing the lsb bit
    }
    return e_success;
}

Status encode_size_to_lsb(int size,EncodeInfo *encInfo)
{
    char buffer[32];

    fread(buffer,32,1,encInfo -> fptr_src_image); // read 32 bytes from source image

    for(int i = 0;i < 32;i++)
    {
        buffer[i] = (buffer[i] & 0xFE) | ((size & (1 << i)) >> i);  
        //encodes each bit of the int size byte in the lsb bit of the buffer by getting each bit of the size and storing it in the lsb bit of image buffer after clearing the lsb bit
    }

    fwrite(buffer,32,1,encInfo -> fptr_stego_image);

    return e_success;
}

//to encode extension of the secret file
Status encode_secret_file_extn(char *file_extn,EncodeInfo *encInfo)
{
    if(encode_data_to_image(file_extn,strlen(file_extn),encInfo) == e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

//to encode size of secret file
Status encode_secret_file_size(long file_size,EncodeInfo *encInfo)
{
    if(encode_size_to_lsb(file_size,encInfo));
    return e_success;
}

//to encode secret file data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[encInfo -> size_secret_file];

    rewind(encInfo -> fptr_secret);

    fread(buffer,encInfo -> size_secret_file,1,encInfo -> fptr_secret); //read the data from secret file and encode it in the imaage

    encode_data_to_image(buffer,encInfo -> size_secret_file,encInfo);

    return e_success;  
}

//to copy remaining data
Status copy_remaining_img_data(FILE *fptr_src,FILE *fptr_dest)
{
    char ch;
    while(fread(&ch,1,1,fptr_src)) //read reamaing data from the source image upto EOF and write in the stego file
        fwrite(&ch,1,1,fptr_dest);

    return e_success;
}