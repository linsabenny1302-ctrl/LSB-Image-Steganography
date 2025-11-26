/*NAME : Linsa Benny
  Description : LSB Image Steganography -> To encode data inside an image by manipulating the LSB
  Sample i/p : beautiful.bmp secret.txt -> encoding
               stego.bmp -> decoding
  Sample o/p : stego.bmp -> encoding
               output.txt -> decoding */
               
#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include<string.h>

int main(int argc,char *argv[])
{
    //to check operation type if first argument is "-e" encoding is choosed
    if(check_operation_type(argv) == e_encode)
    {
        printf("YOU HAVE CHOOSED ENCODING\n");

        EncodeInfo encInfo;
        
        //reading and validating each arguments of encoding
        if(read_and_validate_encode_args(argv,&encInfo) == e_success)
        {
            printf(GREEN"Read and validate is successful\n"RESET);
            if(do_encoding(&encInfo) == e_success)
            {
                printf(CYAN"ENCODING IS SUCCESSFULL...!\n"RESET);
            }
            else
            {
                printf(CYAN"ENCODING IS UN-SUCCESSFULL...!\n"RESET);
                return e_failure;
            }
        }
        else
        {
            printf(RED"Read and validate is un-successful\n"RESET);
            return e_failure;
        }
    }
    //to check operation type if first argument is "-d" encoding is choosed
    else if(check_operation_type(argv) == e_decode)
    {
        printf("YOU HAVE CHOOSED DECODING\n");

        DecodeInfo deInfo;
        //reading and validating each arguments of decoding
        if(read_and_validate_decode_args(argv,&deInfo) == e_success)
        {
            printf(GREEN"Read and validate is successful\n"RESET);

            if(do_decoding(&deInfo) == e_success)
            {
                printf(CYAN"DECODING IS SUCCESSFULL\n"RESET);
            }
            else
            {
                printf(CYAN"DECODING IS UN-SUCCESSFULL\n"RESET);
                return e_failure;
            }
        }
        else
        {
            printf(RED"Read and validate is un-successful\n"RESET);
            return e_failure;
        }
    }
    else
    {   //incase of incorrect arguments
        printf("Pass correct arguments...!\n");
        printf("./a.out -e beautiful.bmp secret.txt --> for encoding\n");
        printf("./a.out -d stego.bmp --> for decoding\n");
    }
    return e_success;   
}

//to check the first argument and determine the operation type
OperationType check_operation_type(char *argv[])
{
    if(argv[1] == NULL)
        return e_unsupported;

    if(strcmp(argv[1], "-e") == 0)
        return e_encode;
    else if(strcmp(argv[1],"-d") == 0)
        return e_decode;
    else
        return e_unsupported;
}
