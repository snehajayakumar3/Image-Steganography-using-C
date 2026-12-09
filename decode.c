#include <stdio.h>
#include<string.h>
#include "decode.h"
#include "common.h"

Status validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char *name=argv[2];
    int len=strlen(name);
    if(name[len-4]!='.' ||
        name[len-3]!='b' ||
        name[len-2]!='m' ||
        name[len-1]!='p' )
        {
            printf("Error, Image should be of .bmp extension.\n");
            return failure;
        }
        else
        decInfo->stego_img_fname=argv[2];
        decInfo->output_fname = "decoded.txt";

    return success;
}
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->stego_image_fptr=fopen(decInfo->stego_img_fname,"rb");
    if(decInfo->stego_image_fptr==NULL)
    {
        printf("Error opening stego image.\n");
        return failure;
    }

    decInfo->output_fptr=fopen(decInfo->output_fname,"wb");
    if(decInfo->output_fptr==NULL)
    { 
        printf("Error creating output file.\n");
        fclose(decInfo->stego_image_fptr);
        return failure; 
    }
    return success;
}
Status decode_1byte_from_lsb(char *buffer_8, char *data)
{
    int i;
    char byte = 0;

    for (i = 0; i < 8; i++)
    {
        byte = (byte << 1) | (buffer_8[i] & 1);
    }

    *data = byte;

    return success;
}
Status decode_4byte_from_lsb(char *buffer_32, int *data)
{
    int i;
    int value = 0;

    for (i = 0; i < 32; i++)
    {
        value = (value << 1) | (buffer_32[i] & 1);
    }

    *data = value;

    return success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    
    int i;
    char buffer[8];
      char magic_string[sizeof(MAGIC_STRING)];
    fseek(decInfo->stego_image_fptr,54,SEEK_SET);
    for(i=0;i<strlen(MAGIC_STRING);i++)
    {
         if (fread(buffer, sizeof(char), 8,
                  decInfo->stego_image_fptr) != 8)
        {
            return failure;
        }
        decode_1byte_from_lsb(buffer,&magic_string[i]);
    }
    magic_string[i]='\0';
     if (strcmp(magic_string, MAGIC_STRING) == 0)
    {
        return success;
    }

    printf("Error: Magic string not found.\n");
    return failure;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    int size;
    char buffer[32];
    if (fread(buffer, sizeof(char), 32,
              decInfo->stego_image_fptr) != 32)
    {
        return failure;
    }

  decode_4byte_from_lsb(buffer, &size); 
        
    decInfo->secret_extn_size = size;

    return success;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];
    int i;
   
   
    for(i=0;i<decInfo->secret_extn_size;i++)
    {
        if(fread(buffer,sizeof(char),8,decInfo->stego_image_fptr) != 8)
        {
            return failure;
        }
        decode_1byte_from_lsb(buffer,&decInfo->secret_extn[i]);
       
    }
        decInfo->secret_extn[i]='\0';
return success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
   int size;
    char buffer[32];
    if (fread(buffer, sizeof(char), 32,
              decInfo->stego_image_fptr) != 32)
    {
        return failure;
    }

    decode_4byte_from_lsb(buffer, &size); 
   

    decInfo->secret_file_size = size;
   

    return success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    int i;
    char buffer[8];
    char data;

    for (i = 0; i < decInfo->secret_file_size; i++)
    {
        if (fread(buffer, sizeof(char), 8,
                  decInfo->stego_image_fptr) != 8)
        {
            return failure;
        }

        decode_1byte_from_lsb(buffer, &data);

        if (fwrite(&data, sizeof(char), 1,
                   decInfo->output_fptr) != 1)
        {
            return failure;
        }
    }

    return success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if (decode_magic_string(decInfo) != success)
        return failure;

    if (decode_secret_file_extn_size(decInfo) != success)
        return failure;

    if (decode_secret_file_extn(decInfo) != success)
        return failure;

    if (decode_secret_file_size(decInfo) != success)
        return failure;

    if (decode_secret_file_data(decInfo) != success)
        return failure;

    return success;
}