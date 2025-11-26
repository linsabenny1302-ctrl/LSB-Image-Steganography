#include<stdio.h>
#include<string.h>
#include "types.h"
#include "decode.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *deInfo)
{
    //reading and validating each arguments of decoding
    //to check whether any of the arguments is missing
    if(argv[1] == NULL || argv[2] == NULL)
    {
        printf("Please enter the correct arguments...!\n");
        return e_failure;
    }
    //to check whether third argument is .bmp file
    if(strstr(argv[2],".bmp") != NULL)
    {
        printf(GREEN".bmp is present\n"RESET);
        deInfo -> stego_image_fname = argv[2];
    }
    else
    {
        printf(RED".bmp is not present\n"RESET);
        return e_failure;
    }

    //to check whether fourth argument is txt file
    if(strstr(argv[3],".txt") != NULL)
    {
        printf(GREEN"output.txt is present\n"RESET);
        deInfo -> output_fname = argv[3];
    }
    else
    {
       deInfo -> output_fname ="output.txt";
    }

    return e_success;
}

Status do_decoding(DecodeInfo *deInfo)
{
    //to open files
    if(open_files_de(deInfo) == e_success)
    {
        printf(GREEN"All the files are open successfully\n"RESET);
    }
    else
    {
        printf(RED"Files are not opened\n"RESET);
        return e_failure;
    }
    if(decode_magic_string_size(deInfo)==e_success)
    {
       // printf("%d\n",deInfo->d_magic_size);
        printf(GREEN"Size of magic string decoded successfully\n"RESET);
    }
    else
    {
         printf(RED"Size of magic string is not decoded successfully\n"RESET);
    }

    if(decode_magic_string(deInfo) == e_success)
    {
    }
    else
    {
        return e_failure;
    }

    if(decode_secret_file_extn_size(deInfo) == e_success)
    {
         printf(GREEN"Secret file extension size decoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Secret file extension size not decoded successfully\n"RESET);
        return e_failure;
    }

    if(decode_secret_file_extn(deInfo) == e_success)
    {
         printf(GREEN"Secret file extension decoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Secret file extension not decoded successfully\n"RESET);
        return e_failure;
    }

    if(decode_secret_file_size(deInfo) == e_success)
    {
        printf(GREEN"Secret file size decoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Secret file size not decoded successfully\n"RESET);
        return e_failure;
    }

    if(decode_secret_file_data(deInfo) == e_success)
    {
        printf(GREEN"Secret file data decoded successfully\n"RESET);
    }
    else
    {
        printf(RED"Secret file data not decoded successfully\n"RESET);
        return e_failure;
    }
    return e_success;
}

//to open files
Status open_files_de(DecodeInfo *deInfo)
{
    deInfo -> fptr_stego_image = fopen(deInfo -> stego_image_fname,"r"); //stego image opened in read mode

    if(deInfo -> fptr_stego_image == NULL)
    {
        printf(RED"Source file is not present\n"RESET);
        return e_failure;
    }

    deInfo -> fptr_output_file = fopen(deInfo -> output_fname,"w"); //output file opened in write mode
    return e_success;
}

//to decode size of magic string
Status decode_magic_string_size(DecodeInfo *deInfo)
{
    fseek(deInfo -> fptr_stego_image,54,SEEK_SET); //skip 54 bytes in the stego image
    
    if(decode_size_from_lsb(&deInfo->d_magic_size,deInfo)==e_success)
    {
        return e_success;
    }
    else
        return e_failure;
}

//to decode magic string
Status decode_magic_string(DecodeInfo *deInfo)
{
    printf("Enter the magic string : "); //read magic string from user
    scanf(" %[^\n]",deInfo -> magic);

    if(decode_data_from_image(deInfo -> d_magic,deInfo->d_magic_size,deInfo) == e_success)
    {
        //printf("%s\n",deInfo->d_magic);
        if(strcmp(deInfo -> d_magic,deInfo -> magic) == 0) //if the user given magic string and decoded magic string is equal then decoding is continued
        {
            printf(GREEN"Magic string is decoded\n"RESET);
        }
        else
        {
            printf(RED"Magic string is not decoded\n"RESET);
            return e_failure;
        }
    }
    else
    {
        return e_failure;
    }
    return e_success;
}

//to decode data from image 
Status decode_data_from_image(char *data,long int size, DecodeInfo *deInfo)
{
    char buffer[size + 1];

    for(int i = 0;i < size;i++)
    {
        fread(deInfo -> image_data,8,1,deInfo -> fptr_stego_image); //read 8 byte from stego image file to a buffer size times

        decode_byte_from_lsb(&buffer[i],deInfo -> image_data); //decode each byte
    }

    buffer[size] = '\0'; //store null character in the last byte 
   // printf("%s\n",buffer);
    strcpy(data,buffer); //copy string from buffer to the data
    return e_success;
}

//to decode byte from lsb 
Status decode_byte_from_lsb(char *data,char *image_buffer)
{
    char ch = 0;
    for(int i = 0;i < 8;i++)
    {
        ch = ch | ((image_buffer[i] & 1) << i); //get lsb bit from each bytes and store it in the ch
    }

    *data = ch;
    return e_success;
}

//to decode size from lsb
Status decode_size_from_lsb(long int *size,DecodeInfo*deInfo)
{
    char buffer[32];
    unsigned int n = 0;

    fread(buffer,32,1,deInfo -> fptr_stego_image); //read 32 bytes from stego image

    for(int i = 0;i < 32;i++)
    {
        n = n | ((buffer[i] & 1) << i); //get lsb bit from each bytes and store it in the ch
    }

    *size = n;

    return e_success;
}

//to decode size of secret file extension size
Status decode_secret_file_extn_size(DecodeInfo *deInfo)
{
    decode_size_from_lsb(&deInfo -> extn_size,deInfo);
    return e_success;
}

//to decode secret file extension
Status decode_secret_file_extn(DecodeInfo *deInfo)
{
    if(decode_data_from_image(deInfo->secret_file_extn,deInfo->extn_size,deInfo)==e_success)
    {   
        //printf("%s\n",decInfo->secret_file_extn);
        char str[20]="Output";
        strcpy(deInfo->output_fname,str);
        deInfo->output_fname=strcat(deInfo->output_fname,deInfo->secret_file_extn); //concatenate the output file name and decoded secret file extension
        deInfo->fptr_output_file=fopen(deInfo->output_fname,"w"); //open output file in write mode
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

//to decode size of secret file
Status decode_secret_file_size(DecodeInfo *deInfo)
{
    decode_size_from_lsb(&deInfo->secret_file_size,deInfo);
    //printf("%lu\n",decInfo->secret_file_size);
    return e_success;
}

//to decode secret file data
Status decode_secret_file_data(DecodeInfo *deInfo)
{   
    char buffer[deInfo->secret_file_size];
    decode_data_from_image(buffer,deInfo->secret_file_size,deInfo);
    //printf("%s\n",buffer);
    fwrite(buffer,deInfo->secret_file_size,1,deInfo->fptr_output_file); //write the decoded secret data to output file
    return e_success;
}