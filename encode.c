#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "common.h"
//check operation
Opr_type check_operation(char *option)
{
    if (strcmp(option, "-e") == 0)
    {
        return encode;
    }
    else if (strcmp(option, "-d") == 0)
    {
        return decode;
    }
    else
    {
        return unsupported;
    }
}
Status validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
       // 1. Validate source image extension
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
        encInfo->src_image_fname=argv[2];
       
          // 2. Validate secret file extension

        if(strstr(argv[3],".txt")==NULL)
        {
            printf("Error, Secret file should be of .txt extension.\n");
            return failure;
        }
        encInfo->secret_fname=argv[3];

//get the extn

       char *extn= strrchr(encInfo->secret_fname,'.');
      if(extn==NULL || strlen(extn) >= sizeof(encInfo->secret_extn))
      {
        return failure;
      }
       strcpy(encInfo->secret_extn,extn);
       encInfo->secret_extn_size=strlen( encInfo->secret_extn);
         // 3. Set output image filename

       if (argv[4] != NULL)
            {
                encInfo->output_image_fname = argv[4];
            }
            else
            {
                encInfo->output_image_fname = "stego.bmp";
            }

            return success;
        }

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */


/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: success or failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "rb");

    if (encInfo->src_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return failure;
    }

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "rb");

    if (encInfo->secret_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);
 fclose(encInfo->src_image_fptr);
    	return failure;
    }

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "wb");

    if (encInfo->output_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->output_image_fname);
fclose(encInfo->src_image_fptr);
    fclose(encInfo->secret_fptr);

    	return failure;
    }

    return success;
}
Status copy_bmp_header(EncodeInfo *encInfo)
{
    char header[54];
    if(fread(header,sizeof(char),54,encInfo->src_image_fptr) != 54)
    {
        printf("Error reading BMP header\n");
        return failure;
    }
    
   if(fwrite(header,sizeof(char),54,encInfo->output_image_fptr) != 54)
   {
    printf("Error writing BMP header\n");
        return failure;
    }
    else
    return success;

   }
   
   
 unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width, height;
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
unsigned int get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    return ftell(fptr);
}

Status check_capacity(EncodeInfo *encInfo)
{
    unsigned int image_size;
    unsigned int required_size;
     
    image_size=get_image_size_for_bmp(encInfo->src_image_fptr);
    
    encInfo->secret_file_size=get_file_size(encInfo->secret_fptr);

    required_size=(strlen(MAGIC_STRING)  + 4 + encInfo->secret_extn_size + 4 + encInfo->secret_file_size)*8;
   if (image_size >= required_size)
    {
        return success;
    }
    else 
    {
        printf("Error, Insufficient image capacity\n");
        return failure;
    }
    
}
Status encode_1byte_to_lsb(char data, char *buffer_8)
{
    int bit,i,j=0;
    for(i=7;i>=0;i--)
    {
        bit=(data>>i)&1;
        buffer_8[j]=(buffer_8[j] & ~1)|bit;
        j++;
    }
    return success;
    
}
Status encode_4byte_to_lsb(int data, char *buffer_32)
{
        int bit;
    int i, j = 0;

    for (i = 31; i >= 0; i--, j++)
    {
        bit = (data >> i) & 1;

        buffer_32[j] = (buffer_32[j] & ~1) | bit;
    }

    return success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8];
    int i;
    for(i=0;i<strlen(magic_string);i++)
    {
        fread(buffer,sizeof(char),8,encInfo->src_image_fptr);
        encode_1byte_to_lsb(magic_string[i],buffer);
        fwrite(buffer,sizeof(char),8,encInfo->output_image_fptr);
    }
    return success;
}
Status encode_secret_file_extn_size(EncodeInfo *encInfo)
{
    char buffer[32];
    
    
    
        fread(buffer,sizeof(char),32,encInfo->src_image_fptr);
        encode_4byte_to_lsb(encInfo->secret_extn_size,buffer);
        fwrite(buffer,sizeof(char),32,encInfo->output_image_fptr);
    
    return success;
}
Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    char buffer[8];
    int i;
    for(i=0;i<encInfo->secret_extn_size;i++)
    {
        if (fread(buffer, sizeof(char), 8,
                  encInfo->src_image_fptr) != 8)
        {
            return failure;
        }
        encode_1byte_to_lsb( encInfo->secret_extn[i],buffer);
        if (fwrite(buffer, sizeof(char), 8,
                   encInfo->output_image_fptr) != 8)
        {
            return failure;
        }
    }
    return success;
}
Status encode_secret_file_size(EncodeInfo *encInfo)
{
    char buffer[32];

    if (fread(buffer, sizeof(char), 32,
              encInfo->src_image_fptr) != 32)
        return failure;

    encode_4byte_to_lsb(encInfo->secret_file_size, buffer);

    if (fwrite(buffer, sizeof(char), 32,
               encInfo->output_image_fptr) != 32)
        return failure;

    return success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer[8];
    char data;
    
    while(fread(&data,sizeof(char),1,encInfo->secret_fptr)==1)
    {
    
        if (fread(buffer, sizeof(char), 8,
                  encInfo->src_image_fptr) != 8)
        {
            return failure;
        }
        encode_1byte_to_lsb(data,buffer);
        if (fwrite(buffer, sizeof(char), 8,
                   encInfo->output_image_fptr) != 8)
        {
            return failure;
        }
    
}
    return success;
}
Status copy_remaining_img_data(EncodeInfo * encInfo)
{
    char ch;
    while(fread(&ch,sizeof(char),1,encInfo->src_image_fptr)==1)
    {
       if (fwrite(&ch, sizeof(char), 1,
                   encInfo->output_image_fptr) != 1)
        {
            return failure;
        }
    }
    return success;
}
Status do_encoding(char *argv[], EncodeInfo *encInfo)
{
    if (open_files(encInfo) != success)
        return failure;

    if (check_capacity(encInfo)  != success)
        return failure;
    fseek(encInfo->src_image_fptr, 0, SEEK_SET);
    rewind(encInfo->secret_fptr);
    if (copy_bmp_header(encInfo)  != success)
        return failure;

        //54 bytes -> header
fseek(encInfo->src_image_fptr, 54, SEEK_SET);
 if (encode_magic_string(MAGIC_STRING, encInfo)  != success)
        return failure;

    if (encode_secret_file_extn_size(encInfo)  != success)
        return failure;

    if (encode_secret_file_extn(encInfo)  != success)
        return failure;

    if (encode_secret_file_size(encInfo)  != success)
        return failure;

    if (encode_secret_file_data(encInfo)  != success)
        return failure;

    if (copy_remaining_img_data(encInfo)  != success)
        return failure;
fclose(encInfo->src_image_fptr);
fclose(encInfo->secret_fptr);
fclose(encInfo->output_image_fptr);
    return success;
}
